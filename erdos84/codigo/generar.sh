#!/bin/zsh
# generar.sh -- regenerates NEW19, F19.txt and F20.txt from the public order-17/18 witness files
# of jrusakie/erdos84-cycle-sets (commit 89c5656): R18_programA.txt and R18_programB.txt.
# usage: zsh generar.sh DIR_WITH_R_FILES OUTDIR
set -e
R=$1; O=$2; mkdir -p $O; EXT=./ext
# programB lines are "mask u-v ..." ; convert to "mask 18 u-v ..."
awk '{printf "%s 18", $1; for(i=2;i<=NF;i++) printf " %s", $i; printf "\n"}' $R/R18_programB.txt > $O/R18B_conv.txt
cp $R/R18_programA.txt $O/R18A.txt
# order 19: one-vertex extensions of the order-18 witnesses, then re-insertion loops
./level.sh 19 $O/R18A.txt $O/F19a.txt
$EXT 19 A 3 1 $O/F19a.txt $O/R18B_conv.txt $O/x19.txt 2>/dev/null
cp $O/x19.txt $O/last.txt; cat $O/x19.txt > $O/xall.txt; i=0
while [ -s $O/last.txt ]; do i=$((i+1)); $EXT 19 C 3 1 $O/F19a.txt,$O/xall.txt $O/last.txt $O/x19_$i.txt 2>/dev/null; cat $O/x19_$i.txt >> $O/xall.txt; cp $O/x19_$i.txt $O/last.txt; done
cat $O/F19a.txt $O/xall.txt > $O/F19.txt
# order 20
./level.sh 20 $O/F19.txt $O/F20.txt
wc -l $O/F19.txt $O/F20.txt
