#!/usr/bin/perl
# eh_filter.pl LIST.txt FILE.s - keep only the FDEs (of the gcc -fexceptions .s) of the functions in LIST (one assembler label per line); #325
open(L, $ARGV[0]) or die; my %keep; while (<L>) { chomp; $keep{$_} = 1 if length } close L;
open(S, $ARGV[1]) or die; local $/; my $t = <S>; close S;
$t =~ s{(\t\.globl "_\*(.*?)\.eh"\n"_\*\2\.eh":\nLSFDE\d+:.*?\nLEFDE\d+:\n)}{ $keep{$2} ? $1 : '' }gse;
open(S, ">$ARGV[1]") or die; print S $t; close S;
