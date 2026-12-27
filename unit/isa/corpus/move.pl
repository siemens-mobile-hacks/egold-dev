use strict;
use warnings;
use IsaCorpus;

my @FLAGS = (0, FLAGS->{all});
my @WORDS = (0x0000, 0x8000, 0xFFFF, 0x1234);

# R0 points to ext4, R1 to ext6, R2 to bit4 in the internal RAM and R3 to ext7, the last word of its page.
group("MOV Rw, register and data");
combine("mov r4, r5", vary(r5 => \@WORDS, psw => \@FLAGS));
add_case("mov r4, r4", r4 => $_) for @WORDS;
combine("mov r4, #$_", vary(psw => \@FLAGS)) for 0 .. 15;
combine(sprintf("mov r4, #0x%04X", $_), vary(psw => \@FLAGS)) for 0x8000, 0xFFFF, 0x1234;
group("MOVB Rb, register and data");
for my $operands ("rl4, rl5", "rl4, rh5", "rh4, rl5", "rh4, rh5", "rl4, rh4", "rh4, rl4", "rl4, rl4") {
	combine("movb $operands", vary(r4 => [0x80C3], r5 => [0x0080, 0x8000, 0x12FF], psw => \@FLAGS));
}
combine("movb rl4, #$_", vary(psw => \@FLAGS)) for 0, 7, 15;
combine("movb rh4, #$_", vary(psw => \@FLAGS)) for "0x80", "0xFF", "0x42";

group("MOV direct memory");
for my $value (@WORDS) {
	combine("mov r4, 0x3FF8", vary(ext4 => [$value], psw => \@FLAGS));
	combine("mov 0x3FF8, r4", vary(r4 => [$value], psw => \@FLAGS));
	add_case("mov r4, 0xFD08", bit4 => $value);
	add_case("mov 0xFD08, r4", r4 => $value);
}
for my $address ("0x3FF8", "0x3FF9", "0xFD08", "0xFD09") {
	for my $register (qw(rl4 rh4)) {
		combine("movb $register, $address", vary(ext4 => [0x8042, 0x4280], bit4 => [0xFF00]));
		combine("movb $address, $register", vary(r4 => [0x8042, 0x4280]));
	}
}

group("MOV indirect");
for my $form ("mov r4, [%s]", "mov [%s], r4", "mov r4, [%s+]", "mov [-%s], r4", "mov [%s], [r3]", "mov [r3], [%s]",
		"mov [%s+], [r3]", "mov [r3], [%s+]", "mov [%s], 0x3FF4", "mov 0x3FF4, [%s]") {
	for my $pointer (qw(r0 r2)) {
		my $word = $pointer eq "r0" ? "ext4" : "bit4";
		combine(sprintf($form, $pointer), vary($word => [0x0000, 0x8000, 0x1234], r4 => [0x0000, 0x8001], ext7 => [0x9ABC]));
	}
}
group("MOVB indirect");
for my $form ("movb rl4, [r0]", "movb rh4, [r0]", "movb [r0], rl4", "movb [r0], rh4", "movb rl4, [r0+]", "movb [-r0], rh4",
		"movb [r0], [r3]", "movb [r0+], [r3]", "movb [r3], [r0+]", "movb [r0], 0x3FF5", "movb 0x3FF5, [r0]") {
	combine($form, vary(r0 => [EXT_POINTER + 8, EXT_POINTER + 9], r3 => [EXT_POINTER + 14, EXT_POINTER + 15], ext4 => [0x8042]));
}

group("MOV with displacement");
for my $displacement (0, 2, 0xFFFE, 0x000A) {
	my $text = sprintf("0x%04X", $displacement);
	my $word = memory_word((EXT_POINTER + 8 + $displacement) & 0xFFFF);
	combine("mov r4, [r0+#$text]", vary($word => [0, 0x8000], psw => \@FLAGS));
	combine("mov [r0+#$text], r4", vary(r4 => [0, 0x8000], psw => \@FLAGS));
}
for my $displacement (1, 2, 0xFFFF) {
	my $text = sprintf("0x%04X", $displacement);
	add_case("movb rl4, [r0+#$text]");
	add_case("movb rh4, [r0+#$text]");
	add_case("movb [r0+#$text], rl4");
	add_case("movb [r0+#$text], rh4");
}
add_case("mov r4, [r5+#0x4000]", r5 => 0xFFF8);
add_case("mov [r5+#0x4000], r4", r5 => 0xFFF8);

group("Source and destination in one register");
for my $instruction ("mov r0, [r0]", "mov [r0], r0", "mov r0, [r0+]", "mov [-r0], r0", "mov [r0], [r0]", "mov [r0+], [r0]",
		"mov [r0], [r0+]", "mov r0, [r0+#2]", "mov [r0+#2], r0", "movb rl0, [r0]", "movb rh0, [r0]", "movb rl0, [r0+]",
		"movb rh0, [r0+]", "movb [r0], rl0", "movb [r0], rh0", "movb [-r0], rl0", "movb [-r0], rh0", "movb [r0+], [r0]",
		"movb [r0], [r0+]", "movb rl0, [r0+#1]", "movb rh0, [r0+#1]", "movb [r0+#1], rl0", "movbz r0, rl0", "movbz r0, rh0",
		"movbs r0, rl0", "movbs r0, rh0", "add r0, [r0]", "add r0, [r0+]", "sub r1, [r1+]", "cmp r1, [r1+]", "addb rl0, [r0+]",
		"addb rh0, [r0+]", "subb rl0, [r0]", "scxt r0, 0x3FF8", "xorb rl0, rh0", "movb rl0, #5") {
	combine($instruction, vary(ext4 => [0x0002, 0x80FF]));
}
add_case("mov r0, [r0+]", r0 => EXT_POINTER + 14);
add_case("mov [-r0], r0", r0 => EXT_POINTER + 16);

for my $op (qw(movbz movbs)) {
	group(uc($op));
	for my $source (qw(rl5 rh5)) {
		combine("$op r4, $source", vary(r5 => [0x0080, 0x8000, 0x7F01, 0xFFFF], psw => \@FLAGS));
		combine("$op 0x3FF8, $source", vary(r5 => [0x0080, 0x8000, 0x7F01], psw => \@FLAGS));
	}
	combine("$op r4, $_", vary(ext4 => [0x0080, 0x8000, 0x7F01], psw => \@FLAGS)) for "0x3FF8", "0x3FF9";
}

group("SCXT, PUSH and POP");
combine("scxt r4, #0x8000", vary(psw => \@FLAGS));
combine("scxt r4, 0x3FF8", vary(ext4 => [0x0000, 0x9234], psw => \@FLAGS));
add_case("scxt mdl, #0x1111");
combine("push r4", vary(r4 => \@WORDS, psw => \@FLAGS));
combine("pop r4", vary(stack8 => \@WORDS, psw => \@FLAGS));
add_case("push $_") for qw(sp mdl mdh cp dpp1);
add_case("pop $_", stack8 => 0x0078) for qw(mdl mdh dpp0);
add_case("push r4\n\tpop r5\n\tpop r6");
add_case("push r4\n\tmov r5, 0xF95E");
add_case("mov 0xF960, r4\n\tpop r5");

group("DPP");
for my $value (0x0077, 0x0078, 0x0377, 0x0003) {
	add_case("mov dpp2, #$value\n\tnop\n\tnop\n\tmov r4, r5");
}
add_case("mov r4, 0xBFF8", dpp2 => 0x77);
add_case("mov 0xBFF8, r4", dpp2 => 0x77);
add_case("mov r4, 0x8002", dpp2 => 0x78);
add_case("mov r4, [r5]", r5 => 0xBFF8, dpp2 => 0x77);
add_case("mov r4, 0x3D08", dpp0 => 3);
add_case("mov dpp0, #0x78\n\tnop\n\tnop\n\tmov r4, 0x0002");
add_case("mov dpp0, #0x03\n\tnop\n\tnop\n\tmov 0x3D08, r4");
combine("mov r4, [r3+]\n\tmov r5, [r3+]", {});
combine("mov [-r3], r4\n\tmov [-r3], r5", vary(r3 => [EXT_POINTER + 18]));

# The word 3FF8 of the page 78 is outside of the windows. It gets the value of R9, the same word of the page 77 is ext4.
use constant OTHER_PAGE => "extp #0x78, #1\n\tmov 0x3FF8, r9\n\t";
use constant FIVE_READS => join("", map { "\n\tmov r$_, [r10]" } 4 .. 8);

group("EXTP and EXTPR");
add_case(OTHER_PAGE."extp #0x78, #1\n\tmov r4, 0x3FF8\n\tmov r5, 0x3FF8");
for my $count (1 .. 4) {
	add_case(OTHER_PAGE."extp #0x78, #$count".FIVE_READS, r10 => 0x3FF8);
	add_case(OTHER_PAGE."extp r5, #$count\n\tnop".FIVE_READS, r10 => 0x3FF8, r5 => 0x78);
	add_case(OTHER_PAGE."extpr #0x78, #$count".FIVE_READS, r10 => 0x3FF8);
}
add_case("extp #0x77, #2\n\tmov r4, [r3+]\n\tmov r5, [r3+]", r3 => 0x3FFC);
add_case("extp #0x77, #1\n\tmov r4, [r5]", r5 => $_) for 0x3FF8, 0x7FF8, 0xBFF8, 0xFFF8;
add_case("extp r5, #1\n\tmov r4, 0x0002", r5 => $_) for 0x0078, 0xFC78;
add_case("extp r5, #2\n\tmov r5, 0x0002\n\tmov r4, 0x0004", r5 => 0x0078);
add_case("extp #0x77, #1\n\tmov 0x3FF8, r4", dpp0 => 3);
add_case("extp #0x77, #1\n\tmov [r0], [r3]", dpp0 => 3);
add_case("extp #0x77, #1\n\tpush r4");
add_case("extp #0x77, #1\n\tmovb rl4, 0x3FF9", dpp0 => 3);
add_case("extp #0x78, #1\n\textp #0x77, #1\n\tmov r4, 0x3FFA\n\tmov r5, 0x3FF8");
add_case(OTHER_PAGE."extp #0x78, #3\n\textp #0x77, #1\n\tmov r4, 0x3FF8\n\tmov r5, 0x3FF8\n\tmov r6, 0x3FF8");
add_case("extp #0x77, #1\n\tmov r4, [r5+#0x10]", r5 => 0x3FE8, dpp0 => 3);
add_case("extpr #0x77, #1\n\tmov 0x3FF8, r4", dpp0 => 3);
add_case("extpr r5, #1\n\tmov r4, 0x3FF8", r5 => 0x77, dpp0 => 3);

group("EXTS and EXTSR");
for my $count (1 .. 4) {
	add_case(OTHER_PAGE."exts #0x1E, #$count".FIVE_READS, r10 => 0x3FF8);
	add_case(OTHER_PAGE."exts r5, #$count\n\tnop".FIVE_READS, r10 => 0x3FF8, r5 => 0x1E);
	add_case(OTHER_PAGE."extsr #0x1E, #$count".FIVE_READS, r10 => 0x3FF8);
}
add_case("exts #0x1D, #1\n\tmov r4, 0xFFF8\n\tmov r5, 0x3FF8");
add_case("exts #0x1E, #1\n\tmov r4, 0x0002");
add_case("exts #0x1D, #2\n\tmov r4, [r5+]\n\tmov r6, r5", r5 => 0xFFFE);
add_case("exts #0x1D, #1\n\tmov r4, [r5]", r5 => $_) for 0xFFF0, 0xFFFE;
add_case("exts r5, #1\n\tmov r4, 0x0002", r5 => $_) for 0x001E, 0xFF1E;
add_case("exts #0x1D, #1\n\tmov 0xFFF8, r4");
add_case("exts #0x00, #1\n\tmov r4, 0xFD08", dpp3 => 0x77);
add_case("exts #0x1D, #1\n\tmov [r5], [r6]", r5 => 0xFFF8, r6 => 0xFFFE);
add_case("exts #0x1E, #1\n\tmov r4, [r5+#0x0004]", r5 => 0xFFFE);
add_case("extsr #0x1D, #1\n\tmov 0xFFF8, r4");
add_case("extsr r5, #1\n\tmov r4, 0x0002", r5 => 0x1E);
add_case("exts #0x1D, #1\n\tbmov r4.3, 4 . 2");

group("EXTR and ATOMIC");
add_case("extr #1\n\tmov r4, r5");
add_case("extr #1\n\tmov r4, 0x3FF8");
add_case("extr #1\n\tbset r4.7");
add_case("extr #1\n\tpush r4");
add_case("atomic #$_\n\tmov r4, 0x3FF8\n\tmov r5, r4\n\tadd r5, r4\n\tmov 0x3FFA, r5\n\tadd r5, r4") for 1 .. 4;

group("Odd word address");
for my $instruction ("mov r4, [r0]", "mov [r0], r4", "mov r4, [r0+]", "mov [-r0], r4", "mov [r0+], [r1]", "mov [r1], [r0+]",
		"mov [r1], [r0]", "add r4, [r0]", "add r4, [r0+]", "cmp r4, [r0]", "mov r4, [r0+#2]", "mov [r0+#2], r4",
		"mov 0x3FF4, [r0]", "mov [r0], 0x3FF4") {
	add_case("$instruction\n\tnop\n\tmov r6, #1\n\tmov r7, #1\n\tmov r8, #1", r0 => EXT_POINTER + 9);
}
# MOV 3FF9, R4. A direct read of an odd address has no case, its low byte is the opcode of the next instruction.
add_case(".word 0xF4F6, 0x3FF9\n\tnop\n\tmov r6, #1\n\tmov r7, #1\n\tmov r8, #1");
add_case("push r4", sp => 0xFD61);
add_case("pop r4", sp => 0xFD61);
add_case("mov r4, [r0+#1]", r0 => EXT_POINTER + 9);

1;
