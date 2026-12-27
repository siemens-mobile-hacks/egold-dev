use strict;
use warnings;
use IsaCorpus;

use constant RANDOM_SEQUENCES => 400;

my @FLAGS = (0, FLAGS->{all});

group("Flags between two instructions");
my @SETTERS = ("add r4, r5", "sub r4, r5", "cmp r4, r5", "and r4, r5", "addb rl4, rl5", "shl r4, #3", "ror r4, #1", "mul r4, r5", "mov r4, r5",
	"movb rh4, rl5", "neg r4", "bset r4.3", "cmpi1 r4, #7", "prior r4, r5", "bcmp r4.1, r5.2", "movbs r4, rl5");
my @READERS = ("mov r6, psw", "push psw", "mov 0x3FF8, psw", "addc r6, r7", "subcb rl6, rh7", "add r6, r7\n\tmov r8, psw",
	"bmov r6.0, psw.1", "jmpr cc_ule, {skip}\n\tadd r6, #1\n{skip}:\n\tmov r8, psw", "jmpr cc_slt, {skip}\n\tadd r6, #1\n{skip}:\n\tcpl r6");
my @OPERANDS = ({ r4 => 0x8000, r5 => 0x8000 }, { r4 => 0x7FFF, r5 => 0xFFFF });
for my $setter (@SETTERS) {
	combine("$setter\n\t$_", @OPERANDS) for @READERS;
}

group("PSW as an operand");
for my $instruction ("mov psw, #0x001F", "add psw, #0x0001", "and psw, #0x000A", "or psw, #0x0015", "xor psw, #0x001F",
		"cmp psw, #0x001F", "addb psw, #0x01", "movb psw, #0x1F", "mov psw, r5", "mov psw, 0x3FF8", "add psw, 0x3FF8", "add 0x3FF8, psw",
		"bset psw.1", "bclr psw.3", "bmov psw.2, r5.0", "bmovn psw.2, r5.0", "bxor psw.0, psw.1", "bcmp psw.1, psw.3",
		"bfldl psw, #0x1F, #0x15", "bfldh psw, #0xF0, #0x50", "scxt psw, #0x0015", "push psw\n\tmov psw, #0\n\tnop\n\tpop psw") {
	combine("$instruction\n\tnop\n\tmov r6, psw", vary(psw => \@FLAGS, r5 => [0x0015], ext4 => [0x000A]));
	combine("$instruction\n\taddc r6, r7\n\tmov r8, psw", vary(psw => \@FLAGS, r5 => [0x0015], ext4 => [0x000A]));
}

group("SP as an operand");
add_case("mov sp, #0xFD58\n\tnop\n\tpush r4");
add_case("sub sp, #4\n\tnop\n\tpush r4");
add_case("add sp, #4\n\tnop\n\tpop r4");
add_case("add r4, sp\n\tpush r4\n\tmov r5, sp");
add_case("push r4\n\tpush r5\n\tmov r6, sp\n\tadd sp, #4\n\tnop\n\tmov r7, sp");
add_case("scxt sp, #0xFD58\n\tnop\n\tnop\n\tmov r4, sp");
add_case("mov 0x3FF8, sp\n\tcmp sp, #0xFD60");
add_case("mov r4, #0xFD59\n\tmov sp, r4\n\tnop\n\tmov r5, sp");

group("CP and register banks");
add_case("mov cp, #0xFA20\n\tnop\n\tnop\n\tnop\n\tmov r4, r5\n\tadd r6, r7");
add_case("scxt cp, #0xFA20\n\tnop\n\tnop\n\tnop\n\tmov r4, #0x1234\n\tmov r5, r4\n\tpop cp\n\tnop\n\tnop\n\tnop\n\tadd r4, r5");
add_case("mov cp, #0xFA02\n\tnop\n\tnop\n\tnop\n\tmov r4, r5\n\tmovb rl0, rh1");
add_case("add cp, #0x20\n\tnop\n\tnop\n\tnop\n\tmovb rh4, rl5\n\tpush r4");
add_case("mov cp, #0xFA20\n\tnop\n\tnop\n\tnop\n\tmov r0, #0x3FF8\n\tmov r4, [r0+]\n\tmov [r0], r0");
add_case("mov r4, cp\n\tadd r4, #2\n\tmov r5, [r4]");
add_case("mov cp, #0xFA20\n\tnop\n\tnop\n\tnop\n\tcalla cc_uc, &{sub}\n\tadd r4, #1\n\tjmpr cc_uc, {end}\n{sub}:\n\tmov r4, r5\n\tret\n{end}:");

group("MD registers as operands");
add_case("mov mdl, #0x1234\n\tmov r4, mdl\n\tmov mdh, r4\n\tmov r5, mdh");
add_case("mul r4, r5\n\tmov r6, mdl\n\tmov r7, mdh\n\tmulu r6, r7\n\tmov r8, mdl", r4 => 0x1234, r5 => 0xFEDC);
add_case("mov mdl, r4\n\tdivu r5\n\tmov r6, mdl\n\tmov r7, mdh", r4 => 50000, r5 => 7);
add_case("mov mdl, r4\n\tdiv r5\n\tmov r6, mdh\n\tmov r7, mdc\n\tand r7, #0x10\n\tmov r8, mdc\n\tand r8, #0x10", r4 => 0x8001, r5 => 7);
add_case("mov mdl, r4\n\tmov mdh, r6\n\tdivlu r5\n\tnop\n\tjmpr cc_v, {end}\n\tmov r7, mdl\n{end}:", r4 => 1, r5 => 0x1000, r6 => $_) for 1, 0x1000;
add_case("mul r4, r5\n\tadd mdl, #1\n\taddc mdh, #0\n\tmov r6, mdl", r4 => 0xFFFF, r5 => 1);
add_case("mul r4, r5\n\tbset mdc.4\n\tmov r6, mdc\n\tand r6, #0x10");

group("Byte operations on special registers");
for my $instruction ("movb mdl, #0x12", "movb mdl, 0x3FF9", "addb mdl, #0x01", "xorb mdl, #0xFF", "subb mdl, 0x3FF8", "movb dpp1, #0x55",
		"movbz mdl, 0x3FF9", "movbs mdl, 0x3FF9", "movb 0x3FF8, mdl", "movb 0x3FF9, mdl", "addb 0x3FF9, mdl", "cmpb mdl, #0x89",
		"movb psw, #0x05", "orb psw, #0x05") {
	add_case("$instruction\n\tnop", dpp1 => 0x178, psw => 0x5000);
}

group("Registers through their memory");
add_case("mov 0xFA08, r5\n\tadd r4, #1");
add_case("mov r4, r5\n\tmov r6, 0xFA08");
add_case("movb 0xFA09, rl5\n\tmov r6, r4");
add_case("movb rh4, rl5\n\tmovb rl6, 0xFA09");
add_case("add 0xFA08, r5\n\tadd r5, r4");
add_case("mov r3, #0xFA08\n\tmov [r3], r5\n\tadd r6, r4\n\tmov r7, [r3]");
add_case("mov r3, #0xFA08\n\tadd r4, #5\n\tadd r5, [r3+]\n\tadd r6, [r3+]");
add_case("mov r3, #0xFA06\n\tmov r4, [r3]\n\tmov [r3], r5\n\tmov r7, r3");
add_case("mov r3, #0xFA06\n\tmov [r3+], [r0]");
add_case("mov r5, #0xFA0A\n\tmov [-r5], r5");
add_case("mov r5, #0xFA10\n\tmovb [-r5], rl5\n\tmov r6, r7");
add_case("extp #3, #2\n\tmov 0x3A08, r5\n\tmov r6, 0x3A08\n\tadd r7, r4");
add_case("exts #0, #1\n\tmov 0xFA08, r5\n\tadd r7, r4");
add_case("cmp r4, 0xFA08\n\tmov r5, #1\n\tcmp r5, 0xFA0A");
add_case("mov 0xFA20, r4\n\tmov cp, #0xFA20\n\tnop\n\tnop\n\tnop\n\tmov r1, r0");
add_case("mov r4, #0\n\tmov r3, #0xFA08\n{loop}:\n\tadd r5, #3\n\tmov [r3], r5\n\tcmp r4, #0x2000\n\tjmpr cc_ult, {loop}", r5 => 1);

# The code segment is 1C. MOV R4, #data4 is E0 n4, ADD R4, #data3 is 08 4n.
group("Code that changes itself");
my $jump_over = "jmpa cc_uc, &{next}\n{next}:\n\tnop\n\tnop\n\tnop\n\tnop";
add_case("mov r5, #0x74E0\n\textp #0x70, #1\n\tmov &{target}, r5\n\t$jump_over\n{target}:\n\tmov r4, #1");
add_case("mov r5, #0x4678\n\textp #0x70, #1\n\tmov &{target} + 2, r5\n\t$jump_over\n{target}:\n\tmov r4, #0x1234");
add_case("mov r6, #0\n{loop}:\n{target}:\n\tmov r4, #1\n\tadd r6, r4\n\tmov r5, #0x74E0\n\textp #0x70, #1\n\tmov &{target}, r5\n\tadd r7, #1"
	."\n\tcmp r7, #3\n\tjmpa cc_ne, &{loop}", r7 => 0);
add_case("mov r6, #0\n{loop}:\n\tcalla cc_uc, &{target}\n\tadd r6, r4\n\tmov r5, #0x74E0\n\textp #0x70, #1\n\tmov &{target}, r5\n\tadd r7, #1"
	."\n\tcmp r7, #3\n\tjmpa cc_ne, &{loop}\n\tjmpa cc_uc, &{end}\n{target}:\n\tmov r4, #1\n\tret\n{end}:", r7 => 0);
add_case("mov r6, #0\n{loop}:\n{target}:\n\tmov r4, #0\n\tadd r6, r4\n\textp #0x70, #1\n\tadd &{target}, r8\n\tnop\n\tadd r7, #1\n\tcmp r7, #8"
	."\n\tjmpa cc_ne, &{loop}", r7 => 0, r8 => 0x1000);

# QEMU translates pages of 512 bytes: the code starts before the offset 0200.
group("Page boundary of QEMU");
for my $offset (0x1F6, 0x1F8, 0x1FA, 0x1FC, 0x1FE) {
	for my $text (
		"mov r4, #0x1234\n\tadd r5, #0x5678\n\tmov r6, 0x3FF8\n\tmov 0x3FF4, r5",
		"extp #0x77, #4\n\tmov r4, 0x3FF8\n\tmov r5, [r0]\n\tadd r6, 0x3FFA\n\tmov 0x3FF4, r6\n\tmov r7, 0x3FFC",
		"extr #4\n\tnop\n\tadd r4, r5\n\tnop\n\tadd r4, r6",
		"atomic #4\n\tadd r4, r5\n\taddc r6, r7\n\tmov r8, psw\n\tadd r4, #0x1111",
		"cmp r4, r5\n\tjmpr cc_ne, {end}\n\tadd r4, #0x1111\n\tadd r5, #0x2222\n{end}:\n\tadd r6, #0x3333",
		"add r4, r5\n\taddc r6, #0x1111\n\taddc r7, #0x2222\n\tcalla cc_uc, &{sub}\n\tjmpr cc_uc, {end}\n{sub}:\n\tadd r8, #1\n\tret\n{end}:",
	) {
		add_case(code($text, offset => $offset));
	}
}

group("EXTP, EXTR and ATOMIC across a branch");
my $prepare = "extp #0x78, #1\n\tmov 0x3FF8, r9\n\t";
for my $prefix ("extp #0x78, #4", "exts #0x1E, #4", "extpr #0x78, #4", "extp #0x78, #3", "extp #0x78, #2") {
	add_case("$prepare$prefix\n\tjmpr cc_uc, {next}\n\tnop\n{next}:\n\tmov r4, 0x3FF8\n\tmov r5, 0x3FF8\n\tmov r6, 0x3FF8\n\tmov r7, 0x3FF8");
	add_case("$prepare$prefix\n\tcmp r4, r4\n\tjmpr cc_ne, {next}\n\tmov r4, 0x3FF8\n{next}:\n\tmov r5, 0x3FF8\n\tmov r6, 0x3FF8");
	add_case("$prepare$prefix\n\tcallr {sub}\n\tmov r5, 0x3FF8\n\tjmpr cc_uc, {end}\n{sub}:\n\tmov r4, 0x3FF8\n\tret\n{end}:\n\tmov r6, 0x3FF8");
	add_case("$prepare$prefix\n\tatomic #1\n\tmov r4, 0x3FF8\n\tmov r5, 0x3FF8\n\tmov r6, 0x3FF8");
	add_case("$prepare$prefix\n\textr #1\n\tmov r4, 0x3FF8\n\tmov r5, 0x3FF8\n\tmov r6, 0x3FF8");
	add_case("$prepare$prefix\n\tmov 0x3FF8, r8\n\tmov r5, 0x3FF8\n\tnop\n\tnop\n\tmov r6, 0x3FF8");
}

# MDL is a register of the SFR area, its number in the ESFR area belongs to another register.
use constant ESFR_READS => "\n\tmov 0x3FF8, mdl\n\tmov 0x3FFA, mdh\n\tmov 0x3FFC, mdl\n\tmov 0x3FFE, mdh\n\tmov 0x4000, mdl";
use constant PAGE_READS => join("", map { "\n\tmov r$_, 0x3FF8" } 4 .. 8);

group("Extension inside of another one");
for my $count (1 .. 4) {
	for my $inner ("extp #0x77, #1", "extp #0x77, #4", "atomic #1", "atomic #4", "extr #1", "extr #4") {
		add_case("extr #$count\n\t$inner".ESFR_READS);
		add_case("extp #0x78, #1\n\tmov 0x3FF8, r9\n\textp #0x78, #$count\n\t$inner".PAGE_READS);
	}
	add_case("extpr #0x77, #$count\n\textp #0x77, #4".ESFR_READS);
	add_case("extpr #0x77, #$count\n\tatomic #4".ESFR_READS);
	add_case("extp #0x78, #1\n\tmov 0x3FF8, r9\n\texts #0x1E, #$count\n\tatomic #4".PAGE_READS);
}

group("Number of instructions before CP is valid");
for my $count (1 .. 3) {
	my $delay = "\n\tnop" x $count;
	add_case("mov cp, #0xFA20$delay\n\tmov r4, r5\n\tmov r6, r7\n\tmov r8, r9");
	add_case("mov r3, #0xFA20\n\tmov cp, r3$delay\n\tadd r4, r5\n\tadd r6, r7");
}

# CPU_MOVB_JB: a write of the other byte of the register right before the jump corrupts the program flow of the PMB7850.
group("Bit jump after a write of its register");
for my $jump ("jb r5.14", "jnb r5.14", "jbc r5.14", "jnbs r5.14", "jnbs r5.2") {
	for my $before ("and r5, r4", "mov r5, r4", "andb rl5, rh4\n\tnop", "nop") {
		combine("$before\n\t$jump, {skip}\n\tcplb rl6\n{skip}:\n\tadd r7, #1", vary(r5 => [0xEB88, 0xAB88]));
	}
	combine("$jump, {skip}\n\t$_\n{skip}:\n\tadd r7, #1", vary(r5 => [0xEB88, 0xAB88]))
		for "cplb rl6", "cpl r6", "negb rl6", "movb rl6, #5", "add r6, #1", "cplb rl5", "add r5, #1";
}

group("Reserved bits");
# BFLDL R4, #0F, #data and BFLDH R4, #0F, #data with data outside of the mask
combine(".word 0xF40A, 0xFF0F", vary(r4 => [0x0000, 0x5A5A]));
combine(".word 0xF41A, 0x0FFF", vary(r4 => [0x0000, 0x5A5A]));
# ATOMIC and EXTR with the reserved codes 01 and 11
add_case(".word $_".ESFR_READS) for "0x40D1", "0x70D1", "0xC0D1", "0xF0D1";

my $random = 0x1D3A;
sub pick {
	my (@items) = @_;
	$random = ($random * 1103515245 + 12345) & 0x7FFFFFFF;
	return $items[($random >> 12) % @items];
}

sub random_word { return "r".pick(4 .. 14) }
sub random_byte { return pick("rl", "rh").pick(4 .. 7) }
sub random_condition { return pick(qw(cc_z cc_nz cc_v cc_nv cc_n cc_nn cc_c cc_nc cc_sgt cc_sle cc_slt cc_sge cc_ugt cc_ule cc_net)) }
sub random_memory { return pick("0x3FF0", "0x3FF6", "0x3FFE", "0x4002", "0xFD04", "0xFD1E", "0xFA0A", "0xFA10") }

# R0 to R3 are the pointers. A sequence moves each one at most twice, so it stays in its window.
sub random_instruction {
	my ($state) = @_;
	my $alu = pick(qw(add addc sub subc and or xor cmp));
	my $kind = pick(0 .. 21);
	return "$alu ".random_word().", ".random_word() if $kind <= 2;
	return "${alu}b ".random_byte().", ".random_byte() if $kind <= 4;
	return sprintf("$alu %s, #0x%04X", random_word(), pick(0x7FFF, 0x8000, 0xFFFF, 0x1234)) if $kind == 5;
	return "$alu ".random_word().", ".random_memory() if $kind == 6;
	return pick(qw(add addc sub subc and or xor))." ".random_memory().", ".random_word() if $kind == 7;
	return "$alu ".random_word().", [r".pick(0 .. 2)."]" if $kind == 8;
	if ($kind == 9) {
		my $pointer = pick(0 .. 2);
		return "mov ".random_word().", [r$pointer]" if $state->{moves}[$pointer]++ >= 2;
		return "$alu ".random_word().", [r$pointer+]";
	}
	return pick(qw(shl shr ashr rol ror))." ".random_word().", #".pick(0, 1, 7, 15) if $kind == 10;
	return pick(qw(shl shr ashr rol ror))." ".random_word().", ".random_word() if $kind == 11;
	return pick(qw(mul mulu))." ".random_word().", ".random_word()."\n\tmov ".random_word().", ".pick(qw(mdl mdh)) if $kind == 12;
	return pick(qw(bmov bmovn band bor bxor bcmp))." ".random_word().".".pick(0 .. 15).", ".random_word().".".pick(0 .. 15) if $kind == 13;
	return pick(qw(bset bclr))." ".random_word().".".pick(0 .. 15) if $kind == 14;
	return pick(qw(movbz movbs))." ".random_word().", ".random_byte() if $kind == 15;
	return pick("mov ".random_word().", psw", "prior ".random_word().", ".random_word(), "neg ".random_word(), "cplb ".random_byte()) if $kind == 16;
	return pick(qw(cmpi1 cmpi2 cmpd1 cmpd2))." ".random_word().", #".pick(0 .. 15) if $kind == 17;
	if ($kind == 18) {
		return "push ".random_word() if $state->{depth} == 0 || $state->{depth} < 4 && pick(0, 1);
		$state->{depth}--;
		return "pop ".random_word();
	}
	return "mov [r".pick(0 .. 2)."], ".random_word() if $kind == 19;
	return "movb ".pick(random_byte().", [r3]", "[r3], ".random_byte()) if $kind == 20;
	return "atomic #2";
}

group("Random sequences");
for my $number (0 .. RANDOM_SEQUENCES - 1) {
	my %state = (depth => 0, moves => [0, 0, 0]);
	my @lines;
	my $label;
	for (1 .. pick(8 .. 16)) {
		my $instruction = random_instruction(\%state);
		$state{depth}++ if $instruction =~ /^push/;
		push @lines, "\t$instruction";
		if (defined($label)) {
			push @lines, "{$label}:";
			undef $label;
		} elsif ($instruction !~ /^atomic/ && pick(0 .. 5) == 0) {
			$label = "skip".@lines;
			my $register = random_word();
			my $has_byte_write = $instruction =~ /b r[lh]/; # CPU_MOVB_JB
			my $jump = pick("jmpr ".random_condition(), pick(qw(jb jnb jbc jnbs))." $register.".pick(0 .. 15));
			$jump = "jmpr ".random_condition() if $has_byte_write;
			push @lines, "\t$jump, {$label}";
		}
	}
	push @lines, "{$label}:" if defined($label);
	add_case(code(join("\n", @lines), name => "random sequence $number"));
}

1;
