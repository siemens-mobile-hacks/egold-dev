use strict;
use warnings;
use IsaCorpus;

use constant DIVISIONS => 250;

# The word after the opcode is the odd address 3FF9. The compared words differ in the high byte, because the low byte
# of a direct read is the opcode of the next instruction. SCXT stores this byte, so it has no case.
group("Odd word address");
for my $opcode ("0xF482", "0xF492", "0xF4A2", "0xF4B2") { # CMPI1, CMPI2, CMPD1, CMPD2 R4, 3FF9
	combine(".word $opcode, 0x3FF9\n\tnop\n\tnop", vary(r4 => [0x1234, 0x7FFF, 0xF000], ext4 => [0x4000, 0xC000]));
}
for my $opcode ("0xF8C5", "0xF9C5", "0xF8D5", "0xF9D5") { # MOVBZ, MOVBS 3FF9, RL4 and RH4
	combine(".word $opcode, 0x3FF9\n\tnop\n\tnop", vary(r4 => [0x7F80, 0x807F]));
}

# The core drops the bit 0 of SP.
group("Odd SP");
add_case(forward("calla cc_uc, &{taken}"), sp => 0xFD61);
add_case(forward("calls 0x1C, &{taken}"), sp => 0xFD61);
add_case(forward("pcall r4, &{taken}"), sp => 0xFD61);
add_case(forward("mov r5, #&{taken}\n\tpush r5\n\tret"), sp => 0xFD61);
add_case("scxt r4, #0x1234", sp => 0xFD61);
add_case("trap #0x20", sp => 0xFD61);

# DPP3 and DPP0 select the pages of the external window: FFF0 to FFFF are ext0 to ext7 and 0000 is ext8.
group("Pointers at the end of the segment");
for my $instruction ("mov r4, [r1+]", "mov [-r1], r4", "mov [r1+], [r0]", "mov [r0], [r1+]", "movb rl4, [r1+]", "movb [-r1], rh4",
		"movb [r1+], [r0]", "movb [r0], [r1+]", "add r4, [r1+]", "cmp r4, [r1+]", "addb rl4, [r1+]", "mov r4, [r1+#2]",
		"mov [r1+#0xFFFE], r4", "movb rl4, [r1+#1]") {
	my $is_byte = $instruction =~ /^\w+b /;
	my @pointers = (0x0000, 0x0002, 0xFFFE, $is_byte ? (0x0001, 0xFFFF) : ());
	combine("$instruction\n\tnop", vary(r1 => \@pointers, r0 => [0xFFF4], dpp0 => [0x78], dpp3 => [0x77]));
}

# The length of the values is random too, so small ones are as frequent as large ones.
sub random_value {
	return random_number(0x10000) >> random_number(12) || 1;
}

sub random_signed_value {
	return (random_value() >> 1 || 1) * pick(1, -1);
}

group("DIVU without an overflow");
add_case("divu r4\n\tnop", mdl => random_value(), r4 => random_value()) for 1 .. DIVISIONS;

group("DIV without an overflow");
add_case("div r4\n\tnop", mdl => random_signed_value() & 0xFFFF, r4 => random_signed_value() & 0xFFFF) for 1 .. DIVISIONS;

group("DIVLU without an overflow");
for (1 .. DIVISIONS) {
	my $divisor = random_value();
	my $quotient = pick(random_value(), 0xFFFF);
	my $dividend = $quotient * $divisor + random_number($divisor);
	add_case("divlu r4\n\tnop", mdl => $dividend & 0xFFFF, mdh => $dividend >> 16, r4 => $divisor);
}

# The remainder has the sign of the dividend.
group("DIVL without an overflow");
for (1 .. DIVISIONS) {
	my $divisor = random_signed_value();
	my $quotient = pick(random_signed_value(), 0x7FFF, -0x8000);
	my $product = $quotient * $divisor;
	my $remainder = random_number(abs($divisor));
	my $dividend = $product < 0 ? $product - $remainder : $product + $remainder;
	add_case("divl r4\n\tnop", mdl => $dividend & 0xFFFF, mdh => ($dividend >> 16) & 0xFFFF, r4 => $divisor & 0xFFFF);
}

1;
