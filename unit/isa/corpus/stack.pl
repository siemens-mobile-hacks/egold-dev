use strict;
use warnings;
use IsaCorpus;

# SP of the base state is FD60. R7 counts the instructions that run after the tested one.
use constant COUNT => "\n\tadd r7, #1" x 4;

sub with_limit {
	my ($limit, $setup, $instruction) = @_;
	my $text = "$setup\n\tmov $limit, r8\n\tnop\n\tnop\n\t$instruction".COUNT."\n\t".EXIT."\n{taken}:".COUNT."\n\t".EXIT_TAKEN;
	return code($text, name => "$setup; $limit = R8; $instruction");
}

for my $entry (["PUSH", "push r4"], ["SCXT", "scxt r4, #0x1234"], ["CALLA", "calla cc_uc, &{taken}"], ["CALLR", "callr {taken}"],
		["CALLI", "calli cc_uc, [r5]"], ["CALLS", "calls 0x1C, &{taken}"], ["PCALL", "pcall r4, &{taken}"], ["TRAP", "trap #0x20"],
		["SUB SP", "sub sp, #2"], ["MOV SP", "mov sp, #0xFD5E"]) {
	my ($name, $instruction) = @$entry;
	group("$name at the overflow limit");
	combine(with_limit("stkov", "mov r5, #&{taken}", $instruction),
		vary(r7 => [0], r8 => [0xFD62, 0xFD60, 0xFD5E, 0xFD5C, 0xFD5A, 0xFD58]));
}

# R6 is the code segment for RETS and RETI, R9 is the word for RETP or PSW for RETI.
for my $entry (["POP", "push r9", "pop r4"], ["RET", "push r5", "ret"], ["RETS", "push r6\n\tpush r5", "rets"],
		["RETP", "push r9\n\tpush r5", "retp r4"], ["RETI", "push r9\n\tpush r6\n\tpush r5", "reti"],
		["ADD SP", "push r9", "add sp, #2"], ["MOV SP", "push r9", "mov sp, #0xFD60"]) {
	my ($name, $setup, $instruction) = @$entry;
	group("$name at the underflow limit");
	combine(with_limit("stkun", "mov r5, #&{taken}\n\t$setup", $instruction),
		vary(r6 => [0x1C], r7 => [0], r8 => [0xFD62, 0xFD60, 0xFD5E, 0xFD5C, 0xFD5A, 0xFD58], r9 => [0x0002]));
}

group("SP outside of the limits");
add_case(with_limit("stkov", "mov sp, #0xFD5C", $_), r7 => 0, r8 => 0xFD60) for "nop", "push r4", "pop r4";
add_case(with_limit("stkun", "mov sp, #0xFD64", $_), r7 => 0, r8 => 0xFD60) for "nop", "push r4", "pop r4";

group("Special registers as operands");
for my $value (0xFD5C, 0xFD64) {
	add_case("pop sp\n\tnop\n\tmov r4, sp\n\tpush r5", stack8 => $value);
	add_case(forward("mov r5, #&{taken}\n\tpush r9\n\tpush r5\n\tnop\n\tretp sp"), r9 => $value);
}
add_case("pop cp\n\tnop\n\tnop\n\tnop\n\tmov r4, r5", stack8 => 0xFA20);
add_case(forward("mov r5, #&{taken}\n\tpush r9\n\tpush r5\n\tnop\n\tretp cp"), r9 => 0xFA20);
for my $value (0x0000, 0x001F, 0x5000) {
	add_case("pop psw", stack8 => $value, psw => $value ^ 0x001F);
	add_case(forward("mov r5, #&{taken}\n\tpush r9\n\tpush r5\n\tnop\n\tretp psw"), r9 => $value);
}
combine(forward("pcall $_, &{taken}"), vary(psw => [0, FLAGS->{all}])) for qw(sp cp psw dpp1);
add_case("push $_", psw => FLAGS->{all}) for qw(psw dpp0 stkov);

group("Stack right after a write of SP");
add_case("mov sp, #0xFD58\n\t$_") for "push r4", "pop r4", "scxt r4, #5", "mov r4, sp";
add_case(forward("mov sp, #0xFD58\n\tcalla cc_uc, &{taken}"));
add_case(forward("mov r5, #&{taken}\n\tpush r5\n\tmov sp, #0xFD5E\n\tret"));

1;
