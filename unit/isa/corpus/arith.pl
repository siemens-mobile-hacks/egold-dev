use strict;
use warnings;
use IsaCorpus;

my @FLAGS = (0, FLAGS->{all});
my @WORDS = (0x0000, 0x0001, 0x7FFF, 0x8000, 0xFFFF, 0x1234, 0xFEDC, 0x00FF);

for my $op (qw(rol ror shl shr ashr)) {
	group(uc($op)." Rw, #data4");
	for my $count (0 .. 15) {
		combine("$op r4, #$count", vary(r4 => [0x8001, 0x5A3C, 0xFFFF], psw => \@FLAGS));
	}
	group(uc($op)." Rw, Rw");
	combine("$op r4, r5", vary(r4 => [0x8001, 0x5A3C], r5 => [0 .. 15], psw => \@FLAGS));
	combine("$op r4, r5", vary(r4 => [0x8001, 0x0000], r5 => [0x10, 0x1F, 0x8000, 0xFFFF]));
	combine("$op r4, r4", vary(r4 => [0x0000, 0x8004, 0x5A3F]));
}

for my $op (qw(mul mulu)) {
	group(uc($op));
	combine("$op r4, r5", vary(r4 => \@WORDS, r5 => \@WORDS));
	combine("$op r4, r4", vary(r4 => \@WORDS, psw => \@FLAGS, mdc => [0, 0x10]));
}

# A division needs one instruction before the next jump, see cpu-errata.
my @DIVISORS = (0x0000, 0x0001, 0x0007, 0x7FFF, 0x8000, 0xFFFF, 0xFFF9);
for my $op (qw(div divu)) {
	group(uc($op));
	combine("$op r4\n\tnop", vary(r4 => \@DIVISORS, mdl => \@WORDS));
	combine("$op r4\n\tnop", vary(r4 => [3], mdl => [100], mdc => [0, 0x10], psw => \@FLAGS));
}
for my $op (qw(divl divlu)) {
	group(uc($op));
	combine("$op r4\n\tnop", vary(
		r4 => \@DIVISORS, mdh => [0x0000, 0x0001, 0x0003, 0x3FFF, 0x7FFF, 0x8000, 0xFFFF, 0xFFFD], mdl => [0x0000, 0x8000, 0x1235, 0xFFFF],
	));
}

group("PRIOR");
combine("prior r4, r5", vary(r5 => [0, 0xFFFF, 0x7FFF, 0x0003, map { 1 << $_ } 0 .. 15], psw => \@FLAGS));
combine("prior r4, r4", vary(r4 => [0, 0x0100]));

for my $op (qw(cmpi1 cmpi2 cmpd1 cmpd2)) {
	group(uc($op));
	combine("$op r4, #$_", vary(r4 => [$_, 0, 0x8000, 0x7FFF], psw => \@FLAGS)) for 0, 1, 7, 15;
	for my $data (0x0000, 0x0001, 0x7FFF, 0x8000, 0xFFFF) {
		combine(sprintf("$op r4, #0x%04X + 0", $data), vary(r4 => [0x0000, 0x0001, 0x7FFF, 0x8000, 0xFFFF]));
		combine("$op r4, 0x3FF8", vary(r4 => [0x0000, 0x0001, 0x7FFF, 0x8000, 0xFFFF], ext4 => [$data]));
	}
}

group("BSET and BCLR");
for my $bit (0 .. 15) {
	for my $op (qw(bset bclr)) {
		combine("$op r4.$bit", vary(r4 => [0x0000, 0xFFFF, 1 << $bit], psw => \@FLAGS));
		combine("$op 3 . $bit", vary(bit3 => [0x0000, 0xFFFF]));
	}
}

for my $op (qw(bmov bmovn band bor bxor bcmp)) {
	group(uc($op));
	combine("$op r4.3, r5.12", vary(r4 => [0xA5A0, 0xA5A8], r5 => [0x0F0F, 0x1F0F], psw => \@FLAGS));
	combine("$op 3 . 15, 4 . 0", vary(bit3 => [0x1234, 0x9234], bit4 => [0x4320, 0x4321]));
	combine("$op r4.0, 4 . 15", vary(r4 => [0x1234, 0x1235], bit4 => [0x4321, 0xC321]));
	combine("$op r4.1, r4.14", vary(r4 => [0x0000, 0x0002, 0x4000, 0x4002]));
	combine("$op r4.5, r4.5", vary(r4 => [0x0000, 0x0020]));
}

group("BFLDL and BFLDH");
for my $op (qw(bfldl bfldh)) {
	for my $field ([0xFF, 0x00], [0xFF, 0xA5], [0x0F, 0x05], [0xF0, 0x50], [0x00, 0x00], [0x18, 0x08]) {
		my $operands = sprintf("#0x%02X, #0x%02X", @$field);
		combine("$op r4, $operands", vary(r4 => [0x0000, 0xFFFF, 0x3C5A], psw => \@FLAGS));
		combine("$op 3, $operands", vary(bit3 => [0x0000, 0xFFFF]));
	}
	combine("$op r4, #0x0F, #0xF5", vary(r4 => [0x0000, 0xFFFF]));
}

1;
