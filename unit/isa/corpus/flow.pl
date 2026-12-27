use strict;
use warnings;
use IsaCorpus;

use constant EXIT => "jmps seg(_isa_exit), sof(_isa_exit)";
use constant EXIT_TAKEN => "jmps seg(_isa_exit_taken), sof(_isa_exit_taken)";

my @CONDITIONS = qw(cc_uc cc_net cc_z cc_nz cc_v cc_nv cc_n cc_nn cc_c cc_nc cc_sgt cc_sle cc_slt cc_sge cc_ugt cc_ule);
my @BIT_VALUES = (0x0000, 0xFFFF);

# The code leaves through the second exit when the instruction goes to {taken}.
sub forward {
	my ($instruction, %options) = @_;
	return code("$instruction\n\tadd r15, #1\n\t".EXIT."\n{taken}:\n\t".EXIT_TAKEN, name => $instruction, %options);
}

sub backward {
	my ($instruction) = @_;
	my $text = "jmpr cc_uc, {start}\n{taken}:\n\t".EXIT_TAKEN."\n{start}:\n\t$instruction\n\tadd r15, #1";
	return code($text, name => "$instruction backward");
}

for my $jump (["JMPR", "jmpr %s, {taken}"], ["JMPA", "jmpa %s, &{taken}"], ["JMPI", "mov r5, #&{taken}\n\tmov psw, r6\n\tnop\n\tjmpi %s, [r5]"],
		["CALLA", "calla %s, &{taken}"], ["CALLI", "mov r5, #&{taken}\n\tmov psw, r6\n\tnop\n\tcalli %s, [r5]"]) {
	my ($name, $format) = @$jump;
	for my $condition (@CONDITIONS) {
		group("$name $condition");
		my $flags = $format =~ /psw/ ? "r6" : "psw";
		combine(forward(sprintf($format, $condition)), vary($flags => [0 .. 31]));
	}
}

group("Backward jumps");
add_case(backward("jmpr cc_uc, {taken}"));
add_case(backward("jmpa cc_uc, &{taken}"));
add_case(backward("callr {taken}"));
add_case(backward("calla cc_uc, &{taken}"));
combine(backward("jmpr cc_z, {taken}"), vary(psw => [0, FLAGS->{z}]));
combine(backward("jb r4.3, {taken}"), vary(r4 => \@BIT_VALUES));

for my $op (qw(jb jnb jbc jnbs)) {
	group(uc($op));
	for my $bit (0, 3, 7, 8, 15) {
		combine(forward("$op r4.$bit, {taken}"), vary(r4 => [@BIT_VALUES, 1 << $bit, 0xFFFF ^ (1 << $bit)], psw => [0, FLAGS->{all}]));
		combine(forward("$op 3 . $bit, {taken}"), vary(bit3 => \@BIT_VALUES, psw => [0, FLAGS->{all}]));
	}
	combine(backward("$op r4.9, {taken}"), vary(r4 => \@BIT_VALUES));
}

group("Unconditional jumps and calls");
add_case(forward("jmps 0x1C, &{taken}"));
add_case(forward("calls 0x1C, &{taken}"));
add_case(forward("callr {taken}"));
combine(forward("pcall r4, &{taken}"), vary(r4 => [0x0000, 0x8000, 0xFFFF, 0x1234], psw => [0, FLAGS->{all}]));
add_case(forward("pcall mdl, &{taken}"));
add_case("trap #0x20", psw => $_) for 0, FLAGS->{all}, 0x5000;

group("Returns");
add_case(forward("mov r5, #&{taken}\n\tpush r5\n\tret"));
add_case(forward("mov r5, #&{taken}\n\tmov r6, #0x1C\n\tpush r6\n\tpush r5\n\trets"));
combine(forward("mov r5, #&{taken}\n\tpush r7\n\tpush r5\n\tmov psw, r6\n\tnop\n\tretp r4"),
	vary(r7 => [0x0000, 0x8000, 0xFFFF, 0x1234], r6 => [0, FLAGS->{all}]));
add_case(forward("mov r5, #&{taken}\n\tpush r5\n\tnop\n\tretp mdl"));
combine(forward("mov r5, #&{taken}\n\tmov r6, #0x1C\n\tpush r7\n\tpush r6\n\tpush r5\n\treti"),
	vary(r7 => [0, FLAGS->{all}, 0x5000, 0x0040], psw => [0, FLAGS->{all}]));
add_case(forward("mov r5, #&{taken}\n\tmov r6, #0xFF1C\n\tpush r6\n\tpush r5\n\trets"));

group("Calls that return");
add_case("calla cc_uc, &{sub}\n\tadd r5, r4\n\tjmpr cc_uc, {end}\n{sub}:\n\tmov r4, #7\n\tret\n{end}:");
add_case("callr {sub}\n\tadd r5, r4\n\tjmpr cc_uc, {end}\n{sub}:\n\tmov r4, #7\n\tret\n{end}:");
add_case("calls 0x1C, &{sub}\n\tadd r5, r4\n\tjmpr cc_uc, {end}\n{sub}:\n\tmov r4, #7\n\trets\n{end}:");
add_case("pcall r7, &{sub}\n\tadd r5, r4\n\tjmpr cc_uc, {end}\n{sub}:\n\tmov r7, #7\n\tretp r7\n{end}:");
add_case("callr {first}\n\tjmpr cc_uc, {end}\n{first}:\n\tcallr {second}\n\tadd r4, #1\n\tret\n{second}:\n\tshl r4, #2\n\tret\n{end}:");
add_case("mov r4, #0\n{sub}:\n\tadd r4, #1\n\tcmp r4, #5\n\tjmpr cc_nn, {end}\n\tcallr {sub}\n\tadd r5, r4\n\tcmp r4, #5\n"
	."\tjmpr cc_n, {end}\n{end}:");

group("Loops");
add_case("mov r4, #0\n{loop}:\n\tadd r4, r5\n\tcmpd1 r5, #1\n\tjmpr cc_ne, {loop}", r5 => 100);
add_case("mov r4, #0\n{loop}:\n\tadd r4, r5\n\tcmpi2 r5, #15\n\tjmpr cc_slt, {loop}", r5 => 1);
add_case("{loop}:\n\taddc r4, r6\n\trol r4, #3\n\tsub r5, #1\n\tjmpa cc_nz, &{loop}", r5 => 1000);
add_case("{loop}:\n\tjbc r4.2, {loop}\n\tjnbs r4.3, {loop}");

group("Odd jump address");
# JMPA cc_UC, 0201; CALLA cc_UC, 0201
add_case(".word $_, 0x0201") for "0x00EA", "0x00CA";
# JMPS, CALLS and RET to an odd address do not trap on the PMB7850. The core runs unknown code, so they have no cases.
add_case("jmpi cc_uc, [r5]", r5 => 0x201);
add_case("calli cc_uc, [r5]", r5 => 0x201);

1;
