#!/bin/zsh
# sequential exact computation of a(k) with sq1, starting from upper bounds M(k)
cd <scratch>/lanes/Z23
typeset -A M
M=(69 3335 70 3359 71 3543 72 3623 73 3651 74 3691 75 3763 76 3803 77 3943 78 3983 79 4123 80 4271)
for k in $(seq $1 $2); do
  ub=${M[$k]}
  while true; do
    q=$((ub-1))
    out=$(./sq1 $q $k 2>/dev/null)
    echo "k=$k query N=$q : $out" >> run1/log.txt
    if [[ $out == NONE* ]]; then
      w=$(./sq1 $ub $k 2>/dev/null)
      echo "k=$k witness at N=$ub : $w" >> run1/log.txt
      echo "RESULT a($k)=$ub" >> run1/log.txt
      break
    else
      mx=$(echo $out | head -1 | awk '{print $NF}')
      echo "k=$k improved witness max=$mx" >> run1/log.txt
      ub=$mx
    fi
  done
done
echo DONE >> run1/log.txt
