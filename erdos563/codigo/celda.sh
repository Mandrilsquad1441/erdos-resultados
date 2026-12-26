#!/bin/zsh
# cell.sh n m t : is there a graph on n vertices in which every m-set has >= t edges of each colour?  (program A)
# Loops over all E allowed by averaging and by colour swap, passing the implied averaging constraints for m+1..n-1.
# LIM (seconds, optional) limits each run.
# Prints UNSAT only if every E run ended with an explicit "result=UNSAT" line; otherwise INCOMPLETE.
n=$1; m=$2; t=$3; BIN=${BIN:-./progA}
C() { echo $(( $1*($1-1)/2 )) }
args=(); mm=$m; tt=$t
while (( mm < n )); do args+=($mm $tt); tt=$(( ( (mm+1)*tt + mm-2 ) / (mm-1) )); mm=$((mm+1)); done
Emin=$tt; Emax=$(( $(C $n)/2 ))
res=UNSAT
for ((E=Emin;E<=Emax;E++)); do out=$(perl -e 'alarm shift; exec @ARGV' ${LIM:-100000} nice -n 15 $BIN $n $E $args 2>/dev/null); echo "$out" | tail -1
  if echo "$out" | grep -q "result=SAT"; then res=SAT; echo "$out" | grep -A$n WITNESS | head -$((n+1)); break
  elif ! echo "$out" | grep -q "result=UNSAT"; then res=INCOMPLETE; break; fi
done
echo "CELL n=$n m=$m t=$t : $res (E range $Emin..$Emax)"
