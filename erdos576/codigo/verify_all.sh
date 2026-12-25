#!/bin/zsh
# verify_all.sh DIR : for every witness DIR/n*_m*.txt run both independent detectors,
# then the control G+e (one non-edge added) which must contain Q3.
D=$1; C=$(dirname $0)
fail=0
for f in $D/n*_m*.txt; do
  b=$(basename $f .txt)
  rB=$($C/verB $f | head -1); eB=$?
  rC=$(python3 -I $C/verC.py $f | head -1)
  python3 -I $C/plus_edge.py $f $D/.ctl_$$.txt 7 > $D/.ctl_$$.e
  cB=$($C/verB $D/.ctl_$$.txt | head -1 | cut -c1-8)
  cC=$(python3 -I $C/verC.py $D/.ctl_$$.txt | head -1 | cut -c1-8)
  echo "$b | verB: $rB | verC: $rC | control $(cat $D/.ctl_$$.e): verB=$cB verC=$cC"
  case "$rB" in PASS*) ;; *) fail=1;; esac
  case "$rC" in PASS*) ;; *) fail=1;; esac
  [ "$cB" = "Q3 FOUND" ] || fail=1
  [ "$cC" = "Q3 FOUND" ] || fail=1
done
rm -f $D/.ctl_$$.txt $D/.ctl_$$.e
echo "ALL_OK=$((1-fail))"
