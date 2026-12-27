package IsaCorpus;

use strict;
use warnings;
use Digest::SHA qw(sha256_hex);
use Exporter qw(import);

our @EXPORT = qw(
	group code forward add_case vary combine memory_word FLAGS EXT_POINTER BIT_POINTER EXIT EXIT_TAKEN
	random_number pick
);

# PSW: E, Z, V, C and N are the bits 4 to 0.
use constant FLAGS => { n => 0x01, c => 0x02, v => 0x04, z => 0x08, e => 0x10, all => 0x1F };

# DPP0 and DPP1 of the base state select neighbouring pages, so the 16 words of the external RAM from 1D'FFF0 have the
# addresses 3FF0 to 400E. The bit-addressable words are at FD00.
use constant EXT_POINTER => 0x3FF0;
use constant BIT_POINTER => 0xFD00;

use constant EXIT => "jmps seg(_isa_exit), sof(_isa_exit)";
use constant EXIT_TAKEN => "jmps seg(_isa_exit_taken), sof(_isa_exit_taken)";

# The order is the one of layout.h.
my @WORDS = (
	(map { "r$_" } 0 .. 15), qw(psw mdl mdh mdc dpp0 dpp1 dpp2 dpp3 cp sp path tfr),
	(map { "bit$_" } 0 .. 15), (map { "stack$_" } 0 .. 15), (map { "ext$_" } 0 .. 15), (map { "bank$_" } 0 .. 15),
);
my %INDEXES = map { $WORDS[$_] => $_ } 0 .. $#WORDS;

my @groups;
my @codes;
my @cases;
my %code_numbers;

sub base_state {
	my %state = map { $_ => 0 } @WORDS;
	$state{"r$_"} = (0x1357 + $_ * 0x2B3D) & 0xFFFF for 0 .. 15;
	$state{r0} = EXT_POINTER + 8;
	$state{r1} = EXT_POINTER + 12;
	$state{r2} = BIT_POINTER + 8;
	$state{r3} = EXT_POINTER + 14;
	$state{"bit$_"} = (0x5AC3 + $_ * 0x1F35) & 0xFFFF for 0 .. 15;
	$state{"stack$_"} = (0xC30F + $_ * 0x0D17) & 0xFFFF for 0 .. 15;
	$state{"ext$_"} = (0x8E21 + $_ * 0x3A6B) & 0xFFFF for 0 .. 15;
	$state{"bank$_"} = (0xB007 + $_ * 0x1111) & 0xFFFF for 0 .. 15;
	@state{qw(mdl mdh dpp0 dpp1 dpp2 dpp3 cp sp)} = (0x6789, 0x0123, 0x77, 0x78, 0x78, 3, 0xFA00, 0xFD60);
	return \%state;
}

sub group {
	my ($name) = @_;
	push @groups, { name => $name, cases => 0 };
}

# The code of a case. A name in braces is a local label, &{name} is its address in the code segment.
# The option "offset" is the address of the code in the segment, "name" is the text for the report.
sub code {
	my ($text, %options) = @_;
	my $offset = $options{offset} // 0x100;
	my $name = $options{name} // $text;
	$name =~ s/\s*\n\s*/; /g;
	my $key = "$offset:$name:$text";
	if (!exists $code_numbers{$key}) {
		$code_numbers{$key} = @codes;
		push @codes, { text => $text, name => $name, offset => $offset };
	}
	return $code_numbers{$key};
}

# The code leaves through the second exit when the instruction goes to {taken}.
sub forward {
	my ($instruction, %options) = @_;
	return code("$instruction\n\tadd r15, #1\n\t".EXIT."\n{taken}:\n\t".EXIT_TAKEN, name => $instruction, %options);
}

# The changes are the words of the base state with new values.
sub add_case {
	my ($code, %changes) = @_;
	$code = code($code) if $code !~ /^\d+$/;
	for my $word (keys %changes) {
		die "Unknown word $word" if !exists $INDEXES{$word};
	}
	push @cases, { code => $code, changes => \%changes };
	$groups[-1]->{cases}++;
}

# All combinations of the values: vary(r4 => [1, 2], r5 => [3]) gives two sets of changes.
sub vary {
	my @result = ({});
	while (my ($word, $values) = splice(@_, 0, 2)) {
		@result = map { my $set = $_; map { { %$set, $word => $_ } } @$values } @result;
	}
	return @result;
}

sub combine {
	my ($code, @variants) = @_;
	add_case($code, %$_) for @variants;
}

my $random = 0x1D3A;

# A number from 0 to $limit - 1. The seed is fixed, so a corpus is always the same.
sub random_number {
	my ($limit) = @_;
	$random = ($random * 1103515245 + 12345) & 0x7FFFFFFF;
	return ($random >> 12) % $limit;
}

sub pick {
	my (@items) = @_;
	return $items[random_number(scalar(@items))];
}

# The word of the state at an address of the external window or of the bit-addressable words.
sub memory_word {
	my ($address) = @_;
	return "ext".(($address - EXT_POINTER) >> 1) if $address >= EXT_POINTER && $address < EXT_POINTER + 32;
	return "bit".(($address - BIT_POINTER) >> 1) if $address >= BIT_POINTER && $address < BIT_POINTER + 32;
	die sprintf("No window at %04X", $address);
}

sub words {
	my @values = @_;
	my $text = "";
	while (my @line = splice(@values, 0, 16)) {
		$text .= "\t.word ".join(", ", map { sprintf("0x%04X", $_ & 0xFFFF) } @line)."\n";
	}
	return $text;
}

sub pointer_table {
	my ($label, @rows) = @_;
	return "\t.balign 2\n\t.globl _$label\n_$label:\n".join("", @rows);
}

sub write_corpus {
	my ($file) = @_;
	my $base = base_state();
	my @base_words = map { $base->{$_} } @WORDS;
	my @inputs;
	for my $case (@cases) {
		my $changes = $case->{changes};
		my @ordered = sort { $INDEXES{$a} <=> $INDEXES{$b} } keys %$changes;
		my @changed = grep { ($changes->{$_} & 0xFFFF) != $base->{$_} } @ordered;
		push @inputs, $case->{code}, scalar(@changed), map { $INDEXES{$_}, $changes->{$_} } @changed;
	}

	my $code_text = "";
	for my $number (0 .. $#codes) {
		my ($text, $offset) = @{$codes[$number]}{qw(text offset)};
		$text =~ s/&\{(\w+)\}/sprintf("0x%X + (.L%d_%s - .Lcode_%d)", $offset, $number, $1, $number)/ge;
		$text =~ s/\{(\w+)\}/.L${number}_$1/g;
		$code_text .= ".Lcode_$number:\n$text\n\t".EXIT."\n.Lcode_end_$number:\n";
	}
	my $names = "";
	$names .= ".Lname_$_:\n\t.asciz \"$codes[$_]->{name}\"\n" for 0 .. $#codes;
	$names .= ".Lgroup_$_:\n\t.asciz \"$groups[$_]->{name}\"\n" for 0 .. $#groups;

	my $data = words(@base_words)."\n".words(@inputs).$code_text.join("", map { "$_->{name} $_->{cases}\n" } @groups);
	my $hash = substr(sha256_hex($data), 0, 8);

	open my $output, ">", $file or die "open($file): $!";
	print $output "#define ISA_CORPUS_HASH 0x$hash\n\n";
	print $output "\t.section .text.isa,\"ax\",\@progbits\n$code_text\n";
	print $output "\t.section .rodata.isa,\"a\",\@progbits\n";
	print $output "\t.balign 2\n\t.globl _isa_group_count\n_isa_group_count:\n\t.word ".scalar(@groups)."\n";
	print $output "\t.globl _isa_corpus_hash\n_isa_corpus_hash:\n\t.long ISA_CORPUS_HASH\n";
	print $output "\t.globl _isa_base\n_isa_base:\n".words(@base_words);
	print $output "\t.globl _isa_inputs\n_isa_inputs:\n".words(@inputs);
	print $output pointer_table("isa_codes", map {
		"\t.long .Lcode_$_, .Lname_$_\n\t.word .Lcode_end_$_ - .Lcode_$_, $codes[$_]->{offset}\n"
	} 0 .. $#codes);
	print $output pointer_table("isa_groups", map { "\t.long .Lgroup_$_\n\t.word $groups[$_]->{cases}\n" } 0 .. $#groups);
	print $output $names;
	close $output;
	return { cases => scalar(@cases), codes => scalar(@codes) };
}

1;
