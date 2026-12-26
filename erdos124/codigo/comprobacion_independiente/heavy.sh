#!/bin/zsh
cd <scratch>/chk124
echo "== big extremal cases"; date
for x in "3,4,8,32 3 1156630105" "3,6,9,10,12 2 1473914231" "3,4,8,34 3 1107980746" "3,6,9,10,15 2 1111111964" "3,4,9,16 3 388072079" "3,4,9,18 3 387125557"; do
  set -- ${=x}; nice -n 15 python3 -I c124.py one $1 $2 $3; date
done
echo "== four bases k=3, T<=2e8"; nice -n 15 python3 -I c124.py table4 3 200000000 tabla.csv | grep -v '^note'; date
echo "== five bases k=2, sample 400 with T<=1e7"; nice -n 15 python3 -I c124.py five 2 cinco_bases_k2.txt 10000000 400; date
