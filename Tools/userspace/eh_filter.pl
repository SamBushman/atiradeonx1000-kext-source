#!/usr/bin/perl
# eh_filter.pl LIST.txt FILE.s - keep only the FDEs (of the gcc -fexceptions .s) of the functions in LIST, and give those the stock's CIE kind; #325
# LIST: first line "#PERS<TAB>personality function", then one "function<TAB>kind" per line.  kind R: the gcc FDE is kept as is (CIE without personality);
# PLR: the FDE points at a zPLR CIE naming the personality and carries the stock's augmentation data (length 4, LSDA pointer 0: no landing pads);
# PR: the FDE points at a zPR CIE naming the personality (augmentation length 0).  The CIEs are the stock's (augmentation and initial instructions).
open(L, $ARGV[0]) or die; my (%keep, $pers); while (<L>) { chomp; my ($n, $k) = split /\t/; if ($n eq '#PERS') { $pers = $k; next } $keep{$n} = $k || 'R' if length $n } close L;
open(S, $ARGV[1]) or die; local $/; my $t = <S>; close S;
my %used;
$t =~ s{(\t\.globl "_\*(.*?)\.eh"\n"_\*\2\.eh":\nLSFDE\d+:.*?\nLEFDE\d+:\n)}{
  my ($blk, $n) = ($1, $2); my $k = $keep{$n};
  if (!$k) { '' }
  elsif ($k eq 'R') { $blk }
  else {
    $used{$k} = 1;
    $blk =~ s/(\.long\tLASFDE\d+-)EH_frame1/$1LEH_CIE_$k/;
    if ($k eq 'PLR') { $blk =~ s/(\t\.set L\$set\$\d+,LFE\d+-LFB\d+\n\t\.long L\$set\$\d+\n)\t\.byte\t0x0\n/$1\t.byte\t0x4\n\t.long\t0\n/ or die "no aug length in FDE of $n" }
    $blk
  }
}gse;
if (%used) {
  die "no personality" unless length $pers;
  my $c = "\t.section __DATA,__const\n\t.align 2\nLEH_pers:\n\t.long\t$pers\n\t.section __TEXT,__eh_frame,coalesced,no_toc+strip_static_syms+live_support\n";
  # initial instructions: def_cfa r1,0 (zPLR: 0c 01 00 + pad; zPR: 0c 01 00 00 00 as in the stock)
  $c .= "LEH_CIE_PLR:\n\t.set LEH_CIE_PLR_l,LEH_CIE_PLR_E-LEH_CIE_PLR_S\n\t.long LEH_CIE_PLR_l\nLEH_CIE_PLR_S:\n\t.long 0x0\n\t.byte 0x1\n\t.ascii \"zPLR\\0\"\n\t.byte 0x1\n\t.byte 0x7c\n\t.byte 0x41\n\t.byte 0x7\n\t.byte 0x90\n\t.long LEH_pers-.\n\t.byte 0x10\n\t.byte 0x10\n\t.byte 0xc\n\t.byte 0x1\n\t.byte 0x0\n\t.align 2\nLEH_CIE_PLR_E:\n" if $used{PLR};
  $c .= "LEH_CIE_PR:\n\t.set LEH_CIE_PR_l,LEH_CIE_PR_E-LEH_CIE_PR_S\n\t.long LEH_CIE_PR_l\nLEH_CIE_PR_S:\n\t.long 0x0\n\t.byte 0x1\n\t.ascii \"zPR\\0\"\n\t.byte 0x1\n\t.byte 0x7c\n\t.byte 0x41\n\t.byte 0x6\n\t.byte 0x90\n\t.long LEH_pers-.\n\t.byte 0x10\n\t.byte 0xc\n\t.byte 0x1\n\t.byte 0x0\n\t.byte 0x0\n\t.byte 0x0\n\t.align 2\nLEH_CIE_PR_E:\n" if $used{PR};
  $t =~ s/(LECIE\d+:\n)/$1$c/ or die "no CIE";
}
open(S, ">$ARGV[1]") or die; print S $t; close S;
