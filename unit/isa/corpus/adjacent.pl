use strict;
use warnings;
use IsaCorpus;

my @CONDITIONS = qw(cc_uc cc_net cc_z cc_nz cc_v cc_nv cc_n cc_nn cc_c cc_nc cc_sgt cc_sle cc_slt cc_sge cc_ugt cc_ule);
my @FLAG_SETS = (0x00, 0x01, 0x02, 0x04, 0x05, 0x08, 0x10, 0x1F);

# R5 is the address of the target. The initial flags are the opposite of the new ones.
sub jump_after_flags {
	my ($setup, $write, $jump) = @_;
	my $text = "mov r5, #&{taken}\n\t${setup}mov psw, r7\n\tnop\n\t$write\n\t$jump\n\tadd r15, #1\n\t".EXIT."\n{taken}:\n\t".EXIT_TAKEN;
	return code($text, name => "$write; $jump");
}

for my $jump (["JMPR", "jmpr %s, {taken}"], ["JMPA", "jmpa %s, &{taken}"], ["JMPI", "jmpi %s, [r5]"],
		["CALLA", "calla %s, &{taken}"], ["CALLI", "calli %s, [r5]"]) {
	my ($name, $format) = @$jump;
	group("$name right after a write of PSW");
	for my $condition (@CONDITIONS) {
		my $instruction = sprintf($format, $condition);
		add_case(jump_after_flags("", "mov psw, r6", $instruction), r6 => $_, r7 => $_ ^ 0x1F) for @FLAG_SETS;
	}
	for my $condition (qw(cc_z cc_nz cc_n cc_c cc_v cc_net cc_sgt cc_ule)) {
		my $instruction = sprintf($format, $condition);
		for my $flags (0x00, 0x1F) {
			add_case(jump_after_flags("push r6\n\t", "pop psw", $instruction), r6 => $flags, r7 => $flags ^ 0x1F);
			add_case(jump_after_flags("", sprintf("bfldl psw, #0x1F, #0x%02X", $flags), $instruction), r7 => $flags ^ 0x1F);
		}
		for my $bit (0 .. 4) {
			add_case(jump_after_flags("", "bset SFR_BIT(CORE_PSW, $bit)", $instruction), r7 => 0);
			add_case(jump_after_flags("", "bclr SFR_BIT(CORE_PSW, $bit)", $instruction), r7 => 0x1F);
		}
	}
}

group("Bit jump on PSW right after a change of the flags");
for my $op (qw(jb jnb jbc jnbs)) {
	for my $bit (0 .. 4) {
		my $jump = "$op SFR_BIT(CORE_PSW, $bit), {taken}";
		combine(jump_after_flags("", "add r8, r9", $jump), vary(r7 => [0, 0x1F], r8 => [0x7FFF, 0x8001], r9 => [0x0001, 0x7FFF, 0x8000]));
		combine(jump_after_flags("", "mov psw, r6", $jump), vary(r7 => [0, 0x1F], r6 => [0, 1 << $bit, 0x1F]));
	}
}

# The word 1E'3FF8 gets R9, the word 1D'FFF8 has another value. The reads show where the override ends.
use constant PAGE_READS => join("", map { "\n\tmov r$_, 0x3FF8" } 10 .. 14);
use constant ESFR_READS => "\n\tmov 0x3FF8, mdl\n\tmov 0x3FFA, mdl\n\tmov 0x3FFC, mdl\n\tmov 0x3FFE, mdl\n\tmov 0x4000, mdl";

sub jump_in_sequence {
	my ($setup, $sequence, $jump, $reads) = @_;
	my $text = "extp #0x78, #1\n\tmov 0x3FF8, r9\n\tmov r5, #&{taken}\n\t$setup$sequence\n\t$jump$reads\n\t".EXIT
		."\n{taken}:$reads\n\t".EXIT_TAKEN;
	return code($text, name => "$sequence; $jump");
}

# The last MOV before the sequence clears Z, so cc_nz jumps and cc_z does not.
my @JUMPS = (
	["JMPR", "", "jmpr cc_nz, {taken}"],
	["JMPA", "", "jmpa cc_uc, &{taken}", "jmpa cc_nz, &{taken}", "jmpa cc_z, &{taken}"],
	["JMPI", "", "jmpi cc_uc, [r5]", "jmpi cc_nz, [r5]", "jmpi cc_z, [r5]"],
	["JMPS", "", "jmps 0x1C, &{taken}"],
	["CALLA", "", "calla cc_uc, &{taken}", "calla cc_nz, &{taken}", "calla cc_z, &{taken}"],
	["CALLI", "", "calli cc_uc, [r5]", "calli cc_nz, [r5]", "calli cc_z, [r5]"],
	["CALLS", "", "calls 0x1C, &{taken}"],
	["PCALL", "", "pcall r4, &{taken}"],
	["RET", "push r5\n\t", "ret"],
	["RETS", "push r6\n\tpush r5\n\t", "rets"],
	["RETP", "push r8\n\tpush r5\n\t", "retp r4"],
	["RETI", "push r7\n\tpush r6\n\tpush r5\n\t", "reti"],
);
for my $entry (@JUMPS) {
	my ($name, $setup, @instructions) = @$entry;
	group("$name inside of EXTP, EXTS and EXTR");
	for my $instruction (@instructions) {
		for my $count (1 .. 4) {
			add_case(jump_in_sequence($setup, "extp #0x78, #$count", $instruction, PAGE_READS), r6 => 0x1C, r7 => 0);
			add_case(jump_in_sequence($setup, "exts #0x1E, #$count", $instruction, PAGE_READS), r6 => 0x1C, r7 => 0);
			add_case(jump_in_sequence($setup, "extr #$count", $instruction, ESFR_READS), r6 => 0x1C, r7 => 0);
		}
		add_case(jump_in_sequence($setup, "extpr #0x77, #4", $instruction, ESFR_READS), r6 => 0x1C, r7 => 0);
		add_case(jump_in_sequence($setup, "extsr #0x1E, #4", $instruction, PAGE_READS), r6 => 0x1C, r7 => 0);
	}
}

# The code segment is 1C. MOV R4, #data4 is E0 n4, so R8 = 1000 adds 1 to the data in every pass.
group("Jump to a target that changes in every pass");
for my $gap (0 .. 2) {
	my $delay = "\n\tnop" x $gap;
	my $start = "mov r6, #0\n{loop}:\n\tmov r4, #1\n\tadd r6, r4\n\tshl r6, #1\n\tshr r9, #1";
	my $change = "\n\textp #0x70, #1\n\tadd &{loop}, r8$delay";
	for my $jump ("jmpr cc_nn, {loop}", "jmpa cc_nn, &{loop}", "jb r9.0, {loop}", "jnb r9.15, {loop}") {
		my $end = $jump =~ /^jnb/ ? "\n\tjmpr cc_n, {end}" : "";
		add_case("$start$change$end\n\t$jump\n{end}:", r8 => 0x1000, r9 => 0x003E);
	}
	add_case("$start$change\n\tjbc r9.0, {loop}", r8 => 0x1000, r9 => 0x003E);
}

# With fewer instructions between the write and the target, the result depends on the prefetch from this memory.
group("Change of an instruction ahead");
for my $gap (3 .. 5) {
	my $delay = "\n\tnop" x $gap;
	my $write = "mov r5, #0x74E0\n\textp #0x70, #1\n\tmov &{target}, r5$delay";
	add_case("$write\n{target}:\n\tmov r4, #1");
	add_case("mov r5, #0x4678\n\textp #0x70, #1\n\tmov &{target} + 2, r5$delay\n{target}:\n\tmov r4, #0x1234");
}

# The displacement 7F is 254 bytes and 80 is -256 bytes from the next instruction.
group("Bit jumps with the longest displacement");
use constant GAP => 248;
for my $op (qw(jb jnb jbc jnbs)) {
	my $jump = "$op r4.3, {taken}";
	my $far_forward = "$jump\n\tadd r15, #1\n\t".EXIT."\n\t.skip ".GAP."\n{taken}:\n\t".EXIT_TAKEN;
	my $far_backward = "jmpr cc_uc, {start}\n{taken}:\n\t".EXIT_TAKEN."\n\t.skip ".GAP."\n{start}:\n\t$jump\n\tadd r15, #1";
	combine(code($far_forward, name => "$jump forward by 254"), vary(r4 => [0x0000, 0xFFFF]));
	combine(code($far_backward, name => "$jump backward by 256"), vary(r4 => [0x0000, 0xFFFF]));
}

# R4 of the bank at FD00 is the bit-addressable word 04 and the memory word FD08.
group("Register bank in the bit-addressable memory");
for my $text (
	"mov r4, #0x1234\n\tmov r5, 0xFD08\n\tbset 4 . 0\n\tmov r6, r4",
	"bclr 4 . 1\n\tmov r5, r4\n\tbset r4.1\n\tmov r6, 0xFD08",
	"mov 0xFD08, r5\n\tadd r4, r6\n\tbfldl 4, #0xF0, #0x50\n\tadd r4, #1",
	"bmov r4.3, 5 . 7\n\tbmovn 5 . 7, r4.3\n\tmov r6, r5",
	"mov r7, #0xFD08\n\tmov r5, [r7+]\n\tmov [r7], r4\n\tadd r5, #1",
	"movb rl4, #0x55\n\tmovb rh4, 0xFD08\n\tmov r5, r4",
	"mul r4, r5\n\tmov r4, mdl\n\tmov 0xFD0A, mdh\n\tadd r5, r4",
) {
	add_case($text, cp => 0xFD00);
}
for my $op (qw(jb jnb jbc jnbs)) {
	for my $bit ("4 . 5", "r4.5") {
		combine("mov r4, r6\n\tnop\n\t$op $bit, {skip}\n\tadd r7, #1\n{skip}:\n\tmov r5, 0xFD08",
			vary(cp => [0xFD00], bit6 => [0x0000, 0x0020, 0xFFFF]));
	}
}

# SP of the base state is FD60. The words are CALLA cc_UC, 0201.
group("Odd target of a call at the overflow limit");
use constant SET_LIMIT => "mov stkov, r8\n\tnop\n\tnop\n\t";
add_case(SET_LIMIT."$_\n\tadd r7, #1", r5 => 0x0201, r8 => 0xFD60) for ".word 0x00CA, 0x0201", "calli cc_uc, [r5]";
# The call does not cross the limit, but the entry of the class B trap does. This is the last case, because its handler
# does not finish.
add_case(SET_LIMIT."calli cc_uc, [r5]\n\tadd r7, #1", r5 => 0x0201, r8 => 0xFD5E);

1;
