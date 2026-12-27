use strict;
use warnings;
use IsaCorpus;

# The code saves two registers in R10 and R12, loads them from R8 and R9 and PSW from R11, and runs the instruction.
# Then it copies PSW and the registers back to R11, R8 and R9 and restores the registers.
sub with_registers {
	my ($first, $second, $instruction) = @_;
	my $text = <<~END;
		mov r10, $first
		mov r12, $second
		mov $first, r8
		mov $second, r9
		nop
		mov psw, r11
		nop
		$instruction
		mov r11, psw
		mov r8, $first
		mov r9, $second
		mov $first, r10
		mov $second, r12
		mov r10, #0
		mov r12, #0
		END
	return code($text, name => $instruction =~ s/SFR_REG\((\w+)\)/$1/gr);
}

# The assembler has no numeric form of the operand reg, so these instructions are bytes.
sub register_instruction {
	my ($opcode, $register, $second_word) = @_;
	my $text = sprintf(".byte 0x%02X, SFR_REG(%s)", $opcode, $register);
	$text .= sprintf("\n\t.word 0x%04X", $second_word) if defined($second_word);
	return $text;
}

use constant ALU_OPCODES => { add => 0x00, addc => 0x10, sub => 0x20, subc => 0x30, cmp => 0x40, xor => 0x50, and => 0x60, or => 0x70 };
use constant MEMORY => 0x3FF8;

# The number of XADRS1_3 belongs to an address register of the bus in the SFR area, so only EXTR may come before a write.
my @WORD_REGISTERS = (
	["GPT_CAPREL", "", MEMORY],
	["XBUS_XADRS1_3", "extr #1\n\t", MEMORY],
	["XBUS_XADRS1_3", "extpr #0x77, #1\n\t", MEMORY],
	["XBUS_XADRS1_3", "extsr #0x1D, #1\n\t", 0xFFF8],
);
my @PAIRS = ([0x7FFF, 0x8001], [0x8000, 0x8000], [0x12FF, 0x0001]);

group("Registers keep their values");
for my $value (0x0000, 0xFFFF, 0x5AA5) {
	add_case(with_registers("GPT_CAPREL", "XBUS_XADRS1_3", "nop"), r8 => $value, r9 => $value ^ 0xFFFF, r11 => 0);
}
# The request bit stays clear, so no interrupt can start.
for my $value (0x00, 0x7F, 0x2A) {
	add_case(with_registers("ITC_IC48", "ITC_IC34", "nop"), r8 => $value, r9 => $value ^ 0x7F, r11 => 0);
	add_case(with_registers("ITC_IC80", "ITC_IC34", "nop"), r8 => $value, r9 => $value ^ 0x7F, r11 => 0);
}

for my $entry (@WORD_REGISTERS) {
	my ($register, $prefix, $memory) = @$entry;
	my $area = $prefix =~ /^(ext\w+)/ ? uc($1) : "SFR";
	my $other = $register eq "GPT_CAPREL" ? "XBUS_XADRS1_3" : "GPT_CAPREL";

	# The second operand is in the memory, in the second word or in the register.
	my $add_forms = sub {
		my ($opcode, $has_data) = @_;
		for my $pair (@PAIRS) {
			my ($first, $second) = @$pair;
			my $instruction = register_instruction($opcode, $register, $has_data ? $second : $memory);
			my $code = with_registers($register, $other, "$prefix$instruction");
			add_case($code, r8 => $first, r9 => 0x1111, r11 => $_, ext4 => $second) for 0, FLAGS->{all};
		}
	};

	group("$area: arithmetic and logic");
	for my $name (sort keys %{+ALU_OPCODES}) {
		my $opcode = ALU_OPCODES->{$name};
		$add_forms->($opcode + $_, 0) for 2, 3;
		$add_forms->($opcode + $_, 1) for 6, 7;
		next if $name eq "cmp";
		$add_forms->($opcode + $_, 0) for 4, 5;
	}

	group("$area: moves");
	$add_forms->($_, 1) for 0xE6, 0xE7; # MOV, MOVB reg, #data16
	$add_forms->($_, 0) for 0xF2, 0xF3, 0xF6, 0xF7; # MOV, MOVB reg, mem and mem, reg
	$add_forms->($_, 0) for 0xC2, 0xC5, 0xD2, 0xD5; # MOVBZ, MOVBS reg, mem and mem, reg

	group("$area: SCXT, PUSH and POP");
	$add_forms->(0xC6, 1);
	$add_forms->(0xD6, 0);
	for my $value (0x0000, 0x8000, 0x1234) {
		my $push = with_registers($register, $other, $prefix.register_instruction(0xEC, $register));
		my $pop = with_registers($register, $other, $prefix.register_instruction(0xFC, $register));
		combine($push, vary(r8 => [$value], r11 => [0, FLAGS->{all}]));
		combine($pop, vary(stack8 => [$value], r11 => [0, FLAGS->{all}]));
	}
}

# IC48 and IC34 have the same number in the areas ESFR and SFR.
use constant BIT_REGISTERS => ("ITC_IC48", "ITC_IC34");
my %PREFIXES = (SFR => "", EXTR => "extr #1\n\t", EXTPR => "extpr #0x77, #1\n\t", EXTSR => "extsr #0x1D, #1\n\t");
my @BIT_VALUES = map { ({ r8 => 0x2A, r9 => 0x15, r11 => $_ }, { r8 => 0x15, r9 => 0x2A, r11 => $_ }) } 0, FLAGS->{all};

for my $area (sort keys %PREFIXES) {
	my $prefix = $PREFIXES{$area};

	group("$area: bits");
	for my $instruction (
		(map { ("bset SFR_BIT(ITC_IC34, $_)", "bclr SFR_BIT(ITC_IC34, $_)") } 0 .. 5),
		(map { ("$_ SFR_BIT(ITC_IC34, 1), r5.12", "$_ r4.3, SFR_BIT(ITC_IC34, 2)", "$_ SFR_BIT(ITC_IC34, 0), SFR_BIT(ITC_IC34, 5)",
			"$_ 3 . 7, SFR_BIT(ITC_IC34, 4)") } qw(bmov bmovn band bor bxor bcmp)),
		(map { "bfldl SFR_BIT(ITC_IC34, 0) >> 4, #0x3F, #$_" } "0x00", "0x3F", "0x19"),
		"bfldl SFR_BIT(ITC_IC34, 0) >> 4, #0x0C, #0x04",
	) {
		combine(with_registers(BIT_REGISTERS, $prefix.$instruction), @BIT_VALUES);
	}

	# A taken bit jump keeps EXTPR and EXTSR active for its target, see cpu-errata.
	group("$area: bit jumps");
	for my $jump (qw(jb jnb jbc jnbs)) {
		for my $bit (0, 3, 5) {
			combine(with_registers(BIT_REGISTERS, "$prefix$jump SFR_BIT(ITC_IC34, $bit), {skip}\n\tadd r7, #1\n{skip}:\n\tnop"),
				@BIT_VALUES);
		}
	}
}

group("EXTR and a bit jump");
for my $jump (qw(jb jnb jbc jnbs)) {
	my $code = "extr #2\n\t$jump SFR_BIT(ITC_IC34, 1), {skip}\n\tnop\n{skip}:\n\tbset SFR_BIT(ITC_IC34, 2)\n\tbset SFR_BIT(ITC_IC34, 4)";
	combine(with_registers(BIT_REGISTERS, $code),
		vary(r8 => [0x00, 0x02], r9 => [0x00, 0x02], r11 => [0]));
}

1;
