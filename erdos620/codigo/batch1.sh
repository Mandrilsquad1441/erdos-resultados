#!/bin/sh
echo "== n=25 K=12"; ./sweep.sh 12 Z5xZ5@1
echo "== n=26 K=12"; ./sweep.sh 12 Z13@2 D13@1
echo "== n=27 K=12"; ./sweep.sh 12 Z3xZ9@1 Z3xZ3xZ3@1 Z9~Z3~4@1
echo "== n=28 K=12"; ./sweep.sh 12 Z14@2 Z2xZ14@1 D14@1 Dic7@1 Z7xZ2xZ2@1
echo "== n=30 K=13"; ./sweep.sh 13 Z15@2 D15@1 Z3xD5@1 Z5xD3@1
echo "== n=32 K=14"; ./sweep.sh 14 Z2xZ16@1 Z4xZ8@1 Z2xZ2xZ8@1 Z2xZ4xZ4@1 Z2xZ2xZ2xZ4@1 Z2xZ2xZ2xZ2xZ2@1 D16@1 Dic8@1 Z2xD8@1 Z4xD4@1 Z2xZ2xD4@1 Z2xDic4@1 Z4xDic2@1
echo "== n=34 K=14"; ./sweep.sh 14 D17@1
echo "== n=36 K=15"; ./sweep.sh 15 Z6xZ6@1 Z2xZ18@1 D18@1 Dic9@1 Z3xZ12@1 Z3xD6@1 D3xD3@1 Z3xZ3xZ4@1 Z2xZ2xZ3xZ3@1 Z3xDic3@1 Z9~Z4~8@1
echo "== n=38 K=16"; ./sweep.sh 16 D19@1
echo "== n=39 K=16"; ./sweep.sh 16 Z13~Z3~3@1
echo "== n=40 K=16"; ./sweep.sh 16 Z2xZ20@1 Z2xZ2xZ10@1 D20@1 Dic10@1 Z5~Z8~2@1 Z4xD5@1 Z2xZ5~Z4~2@1 Z5xD4@1 Z5xDic2@1
echo "== n=42 K=16"; ./sweep.sh 16 D21@1 Z7~Z6~3@1 Z3xD7@1 Z7xD3@1 Z2xZ7~Z3~2@1
echo "== n=44 K=18"; ./sweep.sh 18 Z2xZ22@1 D22@1 Dic11@1
echo "== n=45 K=18"; ./sweep.sh 18 Z3xZ15@1
echo "== n=48 K=18"; ./sweep.sh 18 Z2xZ24@1 Z4xZ12@1 Z2xZ2xZ12@1 D24@1 Dic12@1 Z2xZ2xZ2xZ6@1 Z3xD8@1 Z4xZ2xD3@1
echo DONE
