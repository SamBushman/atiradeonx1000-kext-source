#!/bin/sh
# stockcopy_uninit_control.sh TAG ADDR NEWDISP [TRIALS=200]   (run on the G5, from ~/rung3/fnf_C; issue #322 criterion 2)
# Control for the fnfuzz RUNINIT detector: a byte-patched copy of the STOCK libGLProgrammability in which ONE r1-relative load of _FlattenIf at stock address ADDR has its
# displacement replaced by NEWDISP (a frame slot the function never writes), run as "rebuilt" against the real stock with FNFUZZ_RUNINIT=1 FNFUZZ_STACKFILL2=5a5a5a5a.
# The copy gets a different install-name (same length) - otherwise dlopen hands back the stock image and the control silently compares the stock with itself.
# File offset of a stock address = ADDR - 0x97b7b000 (text section addr 0x97b7bc5c is at file offset 0xc5c).
TAG=$1; ADDR=$2; ND=$3; TR=${4:-200}
cd ~/rung3/fnf_C; mkdir -p sc
S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; P=$HOME/rung3/fnf_C/sc/stock_$TAG.dylib
cp $S $P
perl -e 'my ($f,$addr,$nd)=@ARGV; $addr=hex($addr); $nd=hex($nd); my $off=$addr-0x97b7b000;
open(F,"+<",$f) or die; binmode F; seek(F,$off,0); read(F,my $w,4); my $v=unpack("N",$w);
my $op=$v>>26; my $ra=($v>>16)&31; die sprintf("not a r1 load: %08x\n",$v) unless ($op==32||$op==40||$op==34) && $ra==1;
printf("%08x: %08x disp %x -> %x\n",$addr,$v,$v&0xffff,$nd); $v=($v&0xffff0000)|$nd; seek(F,$off,0); print F pack("N",$v); close F;' $P $ADDR $ND
perl -e 'open(F,"+<",$ARGV[0]); binmode F; read(F,my $b,4096); my $i=index($b,"libGLProgrammability.dylib"); die "no id" if $i<0; seek(F,$i,0); print F "libGLProgrammabilitX.dylib"; close F' $P
printf '#anchor\t_AddAtom\t97b85cd8\tacd8\n1000\t_FlattenIf\t97c0b938\t90938\t3384\tpppp\tv\n' > sc/fi_sc_$TAG.tsv
export FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=glp_flattenif_kill_spec.txt FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=0 FNFUZZ_NANCANON=1 FNFUZZ_ALARM_US=5000000
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1
./fnfuzz_watch sc/fi_sc_$TAG.tsv $S $P $TR < /dev/null > sc/run_$TAG.full 2>&1
grep -a "^DIFF\|^RESULT\|^fnfuzz:" sc/run_$TAG.full | cut -c1-420
echo "UNINIT rows: `grep -a -c 'REBUILT READS UNINITIALISED' sc/run_$TAG.full`"
