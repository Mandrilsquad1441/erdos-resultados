#!/bin/bash
# run_case2.sh N K threads tag : same decision procedure as run_case.sh (proof.md, Theorem 1), but the completions are
# run by bb2 in batch mode (SEEDFILE) instead of one process per leaf.  If the leaf files already exist they are reused.
N=$1; K=$2; T=${3:-6}; TAG=${4:-run}; SD=${SD:-4}
D=$(cd "$(dirname "$0")" && pwd); OUT=$D/../data/${TAG}_N${N}_K${K}
mkdir -p "$OUT"
cE=$((K/2)); cO=$((K-cE-1))
if [ ! -s "$OUT/halfA.txt" ]; then "$D/half" $N $K 1 $cE $T $SD "$OUT/leavesA" > "$OUT/halfA.txt" 2>/dev/null || echo "HALF A FAILED" >> "$OUT/errors.txt"; cat "$OUT"/leavesA.* > "$OUT/leavesA_all.txt"; rm -f "$OUT"/leavesA.[0-9]* "$OUT"/leavesA.split; fi
if [ ! -s "$OUT/halfB.txt" ]; then "$D/half" $N $K 0 $cO $T $SD "$OUT/leavesB" > "$OUT/halfB.txt" 2>/dev/null || echo "HALF B FAILED" >> "$OUT/errors.txt"; cat "$OUT"/leavesB.* > "$OUT/leavesB_all.txt"; rm -f "$OUT"/leavesB.[0-9]* "$OUT"/leavesB.split; fi
SEEDFILE="$OUT/leavesA_all.txt" PROGRESS="$OUT/progressA.txt" "$D/bb2" $N $K $cE $K -1 $T > "$OUT/batchA.txt" || echo "BATCH A FAILED" >> "$OUT/errors.txt"
SEEDFILE="$OUT/leavesB_all.txt" PROGRESS="$OUT/progressB.txt" "$D/bb2" $N $K $K $cO -1 $T > "$OUT/batchB.txt" || echo "BATCH B FAILED" >> "$OUT/errors.txt"
nA=$(wc -l < "$OUT/leavesA_all.txt" | tr -d ' '); nB=$(wc -l < "$OUT/leavesB_all.txt" | tr -d ' ')
hA=$(sed -n 's/.*leaves=\([0-9]*\).*/\1/p' "$OUT/halfA.txt" | head -1); hB=$(sed -n 's/.*leaves=\([0-9]*\).*/\1/p' "$OUT/halfB.txt" | head -1)
dA=$(sed -n 's/.*completed=\([0-9]*\).*/\1/p' "$OUT/batchA.txt"); dB=$(sed -n 's/.*completed=\([0-9]*\).*/\1/p' "$OUT/batchB.txt")
cA=$(sed -n 's/.* covers=\([0-9]*\).*/\1/p' "$OUT/batchA.txt"); cB=$(sed -n 's/.* covers=\([0-9]*\).*/\1/p' "$OUT/batchB.txt")
res=NONE; [ "$((cA+cB))" -gt 0 ] && res=COVER
[ "$nA" = "$hA" -a "$nB" = "$hB" -a "$nA" = "$dA" -a "$nB" = "$dB" -a ! -e "$OUT/errors.txt" ] || res=INCOMPLETE
echo "CASE2 N=$N K=$K capE=$cE capO=$cO result=$res leavesA=$nA (half says $hA) leavesB=$nB (half says $hB) completed=$dA+$dB covers=$((cA+cB)) threads=$T" | tee "$OUT/summary2.txt"
cat "$OUT/halfA.txt" "$OUT/halfB.txt" | grep HALF | tee -a "$OUT/summary2.txt"
cat "$OUT/batchA.txt" "$OUT/batchB.txt" | tee -a "$OUT/summary2.txt"
