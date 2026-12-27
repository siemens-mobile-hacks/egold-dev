use strict;
use warnings;
use IsaCorpus;

my @OPERATIONS = qw(add addc sub subc cmp and or xor);
my @ALL_FLAGS = (0, FLAGS->{c}, FLAGS->{z}, FLAGS->{c} | FLAGS->{z}, FLAGS->{all});
my @WORD_PAIRS = (
	[0x1234, 0x4321], [0x7FFF, 0x0001], [0xFFFF, 0x0001], [0x8000, 0x8000], [0x0000, 0x8000], [0x5555, 0xAAAA],
	[0x0000, 0x0000], [0xFFFF, 0xFFFF], [0x8000, 0x7FFF], [0x0000, 0xFFFF], [0x00FF, 0x0100], [0x1234, 0x1234],
);
my @BYTE_PAIRS = map { [$_->[0] >> 8, $_->[1] >> 8] } @WORD_PAIRS;
my @FORM_PAIRS = @WORD_PAIRS[1 .. 6];

for my $op (@OPERATIONS) {
	my $name = uc($op);

	group("$name Rw, Rw");
	for my $pair (@WORD_PAIRS) {
		combine("$op r4, r5", vary(r4 => [$pair->[0]], r5 => [$pair->[1]], psw => \@ALL_FLAGS));
	}
	combine("$op r4, r4", vary(r4 => [0x0000, 0x8000, 0xFFFF], psw => \@ALL_FLAGS));

	group("$name Rw, memory and data");
	for my $pair (@FORM_PAIRS) {
		my ($first, $second) = @$pair;
		for my $psw (0, FLAGS->{all}) {
			add_case("$op r4, [r0]", r4 => $first, ext4 => $second, psw => $psw);
			add_case("$op r4, [r1+]", r4 => $first, ext6 => $second, psw => $psw);
			add_case(sprintf("$op r4, #0x%04X", $second), r4 => $first, psw => $psw);
			add_case("$op r4, 0x3FF8", r4 => $first, ext4 => $second, psw => $psw);
			add_case("$op 0x3FF8, r4", ext4 => $first, r4 => $second, psw => $psw) if $op ne "cmp";
		}
	}
	for my $data (0 .. 7) {
		combine("$op r4, #$data", vary(r4 => [0, 5, 0xFFFC], psw => [FLAGS->{all}]));
	}
}

for my $op (@OPERATIONS) {
	my $name = uc($op)."B";

	group("$name Rb, Rb");
	for my $pair (@BYTE_PAIRS) {
		my ($first, $second) = @$pair;
		for my $psw (0, FLAGS->{all}) {
			add_case("${op}b rl4, rl5", r4 => 0xA500 | $first, r5 => 0x5A00 | $second, psw => $psw);
			add_case("${op}b rh4, rh5", r4 => ($first << 8) | 0xA5, r5 => ($second << 8) | 0x5A, psw => $psw);
			add_case("${op}b rl4, rh4", r4 => ($second << 8) | $first, psw => $psw);
		}
	}

	group("$name Rb, memory and data");
	for my $pair (@BYTE_PAIRS[1 .. 6]) {
		my ($first, $second) = @$pair;
		my $low = 0x9600 | $second;
		my $high = ($second << 8) | 0x96;
		add_case("${op}b rl4, [r0]", r4 => 0xA500 | $first, ext4 => $low);
		add_case("${op}b rh4, [r0]", r4 => ($first << 8) | 0xA5, r0 => EXT_POINTER + 9, ext4 => $high);
		add_case("${op}b rl4, [r1+]", r4 => 0xA500 | $first, ext6 => $low);
		add_case("${op}b rl4, [r1+]", r4 => 0xA500 | $first, r1 => EXT_POINTER + 13, ext6 => $high);
		add_case(sprintf("${op}b rh4, #0x%02X", $second), r4 => ($first << 8) | 0xA5);
		add_case("${op}b rl4, 0x3FF8", r4 => 0xA500 | $first, ext4 => $low);
		add_case("${op}b rl4, 0x3FF9", r4 => 0xA500 | $first, ext4 => $high);
		next if $op eq "cmp";
		add_case("${op}b 0x3FF8, rh4", ext4 => 0x9600 | $first, r4 => $high);
		add_case("${op}b 0x3FF9, rl4", ext4 => ($first << 8) | 0x96, r4 => $low);
	}
	add_case("${op}b rl4, #$_", r4 => 0xA5FC, psw => FLAGS->{all}) for 0 .. 7;
}

for my $op (qw(neg cpl)) {
	group(uc($op));
	combine("$op r4", vary(r4 => [0, 1, 0x7FFF, 0x8000, 0x8001, 0xFFFF], psw => [0, FLAGS->{all}]));
	group(uc($op)."B");
	for my $value (0, 1, 0x7F, 0x80, 0x81, 0xFF) {
		combine("${op}b rl4", vary(r4 => [0xA500 | $value], psw => [0, FLAGS->{all}]));
		combine("${op}b rh4", vary(r4 => [($value << 8) | 0xA5], psw => [0, FLAGS->{all}]));
	}
}

# R4 and R5 are the operands, R11 is PSW before each instruction. R7 and R8 are the hash of the results and the flags.
sub byte_sweep {
	my ($instruction) = @_;
	my $text = <<~END;
		mov r7, #0
		mov r8, #0
		{first}: mov r5, #0
		{second}: mov r6, r4
		mov psw, r11
		nop
		$instruction
		mov r12, psw
		add r7, r6
		rol r7, #5
		add r8, r12
		xor r8, r7
		rol r8, #7
		add r7, r8
		add r5, #1
		cmp r5, #0x100
		jmpr cc_ne, {second}
		add r4, #1
		cmp r4, r10
		jmpr cc_ne, {first}
		END
	return code($text, name => "$instruction, all operands");
}

for my $op (@OPERATIONS) {
	my $has_carry_input = $op eq "addc" || $op eq "subc";
	group(uc($op)."B, all operands");
	my $code = byte_sweep("${op}b rl6, rl5");
	for my $psw ($has_carry_input ? @ALL_FLAGS[0 .. 3] : 0) {
		add_case($code, r4 => $_ * 16, r10 => ($_ + 1) * 16, r11 => $psw) for 0 .. 15;
	}
}

1;
