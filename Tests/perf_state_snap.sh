#!/bin/sh
# snap.sh TAG : read-only kernel/IOKit state snapshot into ~/rung3/slowstate_snap/TAG
D=$HOME/rung3/slowstate_snap/$1; mkdir -p $D
ioreg -l -w0 > $D/ioreg_full.txt 2>&1
grep -A80 IOKitDiagnostics $D/ioreg_full.txt | head -120 > $D/iokit_diag.txt
vm_stat > $D/vm_stat.txt 2>&1
top -l 1 -n 0 > $D/top.txt 2>&1
kextstat > $D/kextstat.txt 2>&1
sysctl -a 2>/dev/null | egrep "^(vm|kern\.(maxproc|maxvnodes|num_|vm)|hw\.(cpufrequency|busfrequency|l[123]))" > $D/sysctl.txt
ps auxww > $D/ps.txt
vm_stat 1 3 > $D/vm_stat_rate.txt 2>&1
echo snap $1 done
