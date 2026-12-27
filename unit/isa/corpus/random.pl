use strict;
use warnings;
use IsaCorpus;

use constant SEQUENCES => 1000;
use constant GROUP_SEQUENCES => 100;
# The code of all sequences and the test itself must fit in one segment of 64 KiB.
use constant MIN_STEPS => 6;
use constant MAX_STEPS => 12;

my @OPERATIONS = qw(add addc sub subc and or xor cmp);
my @CONDITIONS = qw(cc_z cc_nz cc_v cc_nv cc_n cc_nn cc_c cc_nc cc_sgt cc_sle cc_slt cc_sge cc_ugt cc_ule cc_net);
my $labels = 0;

sub random_register { return "r".pick(4 .. 14) }
sub random_byte_register { return pick("rl", "rh").pick(4 .. 7) }
sub random_bit { return random_register().".".random_number(16) }
sub random_data { return sprintf("#0x%04X", pick(0x7FFF, 0x8000, 0xFFFF, 0x1234, random_number(0x10000))) }
sub random_memory { return pick("0x3FF0", "0x3FF6", "0x3FFE", "0x4002", "0xFD04", "0xFD1E", "0xFA0A", "0xFA10") }
sub random_byte_memory { return pick("0x3FF1", "0x3FF6", "0x3FFF", "0x4002", "0xFD05", "0xFD1E", "0xFA0B", "0xFA10") }

# An instruction that changes only R4 to R14 and the flags.
sub register_instruction {
	my $operation = pick(@OPERATIONS);
	my $shift = pick(qw(shl shr ashr rol ror));
	return pick(
		"$operation ".random_register().", ".random_register(),
		"${operation}b ".random_byte_register().", ".random_byte_register(),
		"$operation ".random_register().", ".random_data(),
		"$shift ".random_register().", #".random_number(16),
		"$shift ".random_register().", ".random_register(),
		pick(qw(bmov bmovn band bor bxor bcmp))." ".random_bit().", ".random_bit(),
		pick(qw(bset bclr))." ".random_bit(),
		pick(qw(movbz movbs))." ".random_register().", ".random_byte_register(),
		"prior ".random_register().", ".random_register(),
		pick("neg", "cpl")." ".random_register(),
		pick("negb", "cplb")." ".random_byte_register(),
		pick(qw(cmpi1 cmpi2 cmpd1 cmpd2))." ".random_register().", #".random_number(16),
	);
}

# The assembler encodes PSW as an address in the memory, so this read may not follow EXTP or EXTS.
sub flags {
	return "mov ".random_register().", psw";
}

sub multiplication {
	return pick(qw(mul mulu))." ".random_register().", ".random_register()."\n\tmov ".random_register().", ".pick(qw(mdl mdh));
}

# The divisors do not overflow, isa-arith has the other ones.
sub division {
	my $divisor = random_register();
	my $setup = "mov $divisor, #".pick(2, 3, 0x1234, 0x7FFF, 0x8001);
	my $result = "nop\n\tmov ".random_register().", ".pick(qw(mdl mdh));
	return "$setup\n\tmov mdh, #1\n\tdivlu $divisor\n\t$result" if random_number(3) == 0;
	return "$setup\n\tmov mdl, ".random_register()."\n\t".pick("div", "divu")." $divisor\n\t$result";
}

sub special_register {
	my $register = pick(qw(mdl mdh));
	my $operation = pick(@OPERATIONS);
	return pick(
		"mov $register, ".random_register(),
		"mov ".random_register().", $register",
		"$operation $register, ".random_data(),
		"$operation $register, ".random_memory(),
		"mov $register, ".random_memory(),
	);
}

sub direct_memory {
	my $operation = pick(@OPERATIONS);
	my $write = pick(qw(add addc sub subc and or xor mov));
	return pick(
		"$operation ".random_register().", ".random_memory(),
		"$write ".random_memory().", ".random_register(),
		"${operation}b ".random_byte_register().", ".random_byte_memory(),
		"${write}b ".random_byte_memory().", ".random_byte_register(),
		pick(qw(movbz movbs))." ".random_register().", ".random_byte_memory(),
		pick(qw(movbz movbs))." ".random_memory().", ".random_byte_register(),
		pick(qw(cmpi1 cmpi2 cmpd1 cmpd2))." ".random_register().", ".random_memory(),
	);
}

# R0 to R3 are the pointers, R3 is the one of the bytes. Each one moves only a few times, so it stays in its window.
sub indirect_memory {
	my ($state) = @_;
	my $number = random_number(4);
	my $pointer = "r$number";
	my $suffix = $number == 3 ? "b" : "";
	my $register = $number == 3 ? random_byte_register() : random_register();
	my $operation = pick(@OPERATIONS).$suffix;
	if (random_number(2) || $state->{moves}[$number]++ >= 2) {
		my $displacement = pick(0, 2, 4, 0xFFFC, 0xFFFE);
		return pick(
			"mov$suffix $register, [$pointer]",
			"mov$suffix [$pointer], $register",
			"$operation $register, [$pointer]",
			"mov$suffix $register, [$pointer+#$displacement]",
			"mov$suffix [$pointer+#$displacement], $register",
		);
	}
	return pick("mov$suffix $register, [$pointer+]", "mov$suffix [-$pointer], $register", "$operation $register, [$pointer+]");
}

sub stack {
	my ($state) = @_;
	if ($state->{depth} == 0 || $state->{depth} < 4 && random_number(2)) {
		$state->{depth}++;
		return pick("push ".random_register(), "scxt ".random_register().", ".random_data());
	}
	$state->{depth}--;
	return "pop ".random_register();
}

# The page 77 has ext0 to ext7 at 3FF0, they are at FFF0 in the segment 1D. The page 78 has ext8 to ext15 at 0000.
sub extension {
	my $count = pick(1 .. 4);
	my ($prefix, $base) = @{pick(
		["extp #0x77", 0x3FF0], ["extp #0x78", 0x8000], ["extpr #0x77", 0xBFF0],
		["exts #0x1D", 0xFFF0], ["exts #0x1E", 0x0000], ["extsr #0x1D", 0xFFF0],
	)};
	my @lines = "$prefix, #$count";
	for (1 .. $count) {
		my $address = sprintf("0x%04X", $base + 2 * random_number(8));
		push @lines, pick(
			register_instruction(),
			"mov ".random_register().", $address",
			"mov $address, ".random_register(),
			"add ".random_register().", $address",
			"xor $address, ".random_register(),
			"movb ".random_byte_register().", $address",
		);
	}
	return join("\n\t", @lines);
}

sub locked {
	my $count = pick(1 .. 4);
	return join("\n\t", pick("atomic", "extr")." #$count", map { register_instruction() } 1 .. $count);
}

sub subroutine {
	my $number = $labels++;
	my $body = join("\n\t", map { register_instruction() } 1 .. pick(1 .. 3));
	my $register = random_register();
	my ($call, $return) = @{pick(
		["callr {sub$number}", "ret"],
		["calla cc_uc, &{sub$number}", "ret"],
		["calls 0x1C, &{sub$number}", "rets"],
		["pcall $register, &{sub$number}", "retp $register"],
	)};
	return "$call\n\t".register_instruction()."\n\tjmpr cc_uc, {end$number}\n{sub$number}:\n\t$body\n\t$return\n{end$number}:";
}

my @GENERATORS = (
	(\&register_instruction) x 5, \&flags, (\&direct_memory) x 3, (\&indirect_memory) x 4, (\&stack) x 2,
	\&multiplication, \&division, \&special_register, \&extension, \&locked, \&subroutine,
);

# A bit jump right after a byte write of its register corrupts the program flow, see CPU_MOVB_JB in sequences.pl.
sub jump {
	my ($previous, $label) = @_;
	my $has_byte_write = $previous =~ /^\s*(?!sub )\w+b /m;
	return pick(qw(jb jnb jbc jnbs))." ".random_bit().", {$label}" if !$has_byte_write && random_number(2);

	my $condition = pick(@CONDITIONS);
	return pick("jmpr $condition, {$label}", "jmpa $condition, &{$label}");
}

sub sequence {
	my %state = (depth => 0, moves => [0, 0, 0, 0]);
	my $text = "";
	my $label;
	for (1 .. pick(MIN_STEPS .. MAX_STEPS)) {
		my $instruction = pick(@GENERATORS)->(\%state);
		$text .= "\t$instruction\n";
		if (defined($label)) {
			$text .= "{$label}:\n";
			undef $label;
		} elsif (random_number(6) == 0) {
			$label = "skip".$labels++;
			$text .= "\t".jump($instruction, $label)."\n";
		}
	}
	$text .= "{$label}:" if defined($label);
	return $text;
}

for my $number (0 .. SEQUENCES - 1) {
	group("Sequences from $number") if $number % GROUP_SEQUENCES == 0;
	add_case(code(sequence(), name => "random sequence $number"));
}

1;
