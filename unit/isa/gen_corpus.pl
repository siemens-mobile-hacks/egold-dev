#!/usr/bin/env perl
use strict;
use warnings;
use FindBin qw($RealBin);
use lib $RealBin;
use IsaCorpus;

die "Usage: $0 CORPUS OUTPUT.inc\n" if @ARGV != 2;
my ($name, $output) = @ARGV;
my $file = "$RealBin/corpus/$name.pl";
defined(do $file) or die "$file: ".($@ || $!);
my $corpus = IsaCorpus::write_corpus($output);
print "$name: $corpus->{cases} cases, $corpus->{codes} codes\n";
