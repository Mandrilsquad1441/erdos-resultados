#!/bin/zsh
# level.sh N prevfamily outfamily  -- builds family for order N from family for order <= N-1
N=$1; PREV=$2; OUT=$3; W=work_$N; mkdir -p $W
EXT=./ext
$EXT $N A 3 1 $PREV $PREV $W/a.txt 2>>$W/log
cat $W/a.txt > $W/new.txt; cp $W/a.txt $W/last.txt
i=0
while [ -s $W/last.txt ]; do
  i=$((i+1))
  $EXT $N C 3 1 $PREV,$W/new.txt $W/last.txt $W/c$i.txt 2>>$W/log
  cat $W/c$i.txt >> $W/new.txt; cp $W/c$i.txt $W/last.txt
done
$EXT $N C 4 0 $PREV,$W/new.txt $W/new.txt $W/d.txt 2>>$W/log
cp $W/d.txt $W/last.txt; cat $W/d.txt >> $W/new.txt
while [ -s $W/last.txt ]; do
  i=$((i+1))
  $EXT $N C 3 1 $PREV,$W/new.txt $W/last.txt $W/c$i.txt 2>>$W/log
  cat $W/c$i.txt >> $W/new.txt; cp $W/c$i.txt $W/last.txt
done
cat $PREV $W/new.txt > $OUT
echo "N=$N prev=$(wc -l < $PREV) new=$(wc -l < $W/new.txt) total=$(wc -l < $OUT)"
