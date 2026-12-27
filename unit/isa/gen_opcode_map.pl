#!/usr/bin/env perl
# Writes the first words that the opcode map may run, their second words and the base state.
use strict;
use warnings;
use Digest::SHA qw(sha256_hex);

die "Usage: $0 OUTPUT.inc\n" if @ARGV != 1;
my ($output) = @ARGV;

# The second word is MOV R15, #5. As an address it selects the word 1E'1FE0 or the code at 1C'5FE0.
use constant SECOND_WORD => 0x5FE0;
# A bit operation with two addresses takes this one: the word FD80 of the internal RAM.
use constant BIT_SECOND_WORD => 0x0140;

my %SYSTEM_OPCODES = map { $_ => 1 } 0x87, 0x97, 0xA5, 0xB5, 0xB7; # IDLE, PWRDN, DISWDT, EINIT, SRST
my %REGISTER_OPCODES = map { $_ => 1 }
	0xC2, 0xC5, 0xC6, 0xD2, 0xD5, 0xD6, 0xE2, 0xE6, 0xE7, 0xEB, 0xEC, 0xF2, 0xF3, 0xF6, 0xF7, 0xFC;
my %TWO_BIT_OPCODES = map { $_ => 1 } 0x2A, 0x3A, 0x4A, 0x5A, 0x6A, 0x7A;

sub is_register_opcode {
	my ($opcode) = @_;
	return $opcode < 0x80 && ($opcode & 0x0F) >= 2 && ($opcode & 0x0F) <= 7 || $REGISTER_OPCODES{$opcode};
}

sub is_bit_opcode {
	my ($opcode) = @_;
	return ($opcode & 0x0F) >= 0x0E || ($opcode & 0x0F) == 0x0A && $opcode < 0xC0;
}

# Special registers are not allowed, because a write to an unknown one may change the pins or the clock.
sub is_allowed {
	my ($opcode, $high) = @_;
	return 0 if $SYSTEM_OPCODES{$opcode};
	return $high >= 0xF0 || $high == 0x06 || $high == 0x07 if is_register_opcode($opcode); # Rn, MDH, MDL
	return $high < 0x80 || $high >= 0xF0 if is_bit_opcode($opcode);
	return $high == 0x1C if $opcode == 0xFA || $opcode == 0xDA; # JMPS, CALLS
	return ($high >> 1) == 0x20 if $opcode == 0x9B; # TRAP
	# JMPR and CALLR may not go to themselves or to the middle of a jump.
	return $high != 0xFF && $high != 0xFE && $high != 0x06 if ($opcode & 0x0F) == 0x0D || $opcode == 0xBB;
	return 1;
}

my @base = ((map { 0x3FF0 + 2 * $_ } 0 .. 15), 0, 0x6789, 0x0123, 0, 0x77, 0x78, 0x78, 3, 0xFA00, 0xFD60, 0, 0);
push @base, map { (0x5AC3 + $_ * 0x1F35) & 0xFFFF } 0 .. 15;
# The stack: IP or the word for RETP, CSP and PSW of a return.
push @base, (map { (0xC30F + $_ * 0x0D17) & 0xFFFF } 0 .. 7), 0x3FF0, 0x001C, 0x0000, (map { 0x1111 * $_ } 1 .. 5);
push @base, map { (0x8E21 + $_ * 0x3A6B) & 0xFFFF } 0 .. 15;
push @base, map { (0x2B07 + $_ * 0x4D13) & 0xFFFF } 0 .. 15;

my @allowed;
for my $opcode (0 .. 255) {
	for my $first (map { $_ * 16 } 0 .. 15) {
		my $mask = 0;
		$mask |= is_allowed($opcode, $first + $_) ? 1 << $_ : 0 for 0 .. 15;
		push @allowed, $mask;
	}
}
my @second_words = map { $TWO_BIT_OPCODES{$_} ? BIT_SECOND_WORD : SECOND_WORD } 0 .. 255;

sub table {
	my ($label, @words) = @_;
	my $text = "\t.globl _$label\n_$label:\n";
	while (my @line = splice(@words, 0, 16)) {
		$text .= "\t.word ".join(", ", map { sprintf("0x%04X", $_) } @line)."\n";
	}
	return $text;
}

my $tables = table("isa_base", @base)
	.table("isa_opcode_allowed", @allowed)
	.table("isa_opcode_second_words", @second_words);
open my $file, ">", $output or die "open($output): $!";
print $file "#define ISA_CORPUS_HASH 0x".substr(sha256_hex($tables), 0, 8)."\n\n";
print $file "\t.section .rodata.isa,\"a\",\@progbits\n\t.balign 2\n$tables";
print $file "\t.globl _isa_corpus_hash\n_isa_corpus_hash:\n\t.long ISA_CORPUS_HASH\n";
close $file;
