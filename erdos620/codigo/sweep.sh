#!/bin/sh
# usage: sweep.sh K spec...   (spec = NAME:blocks with ':' in NAME written as '~')
K=$1; shift
for spec in "$@"; do name=$(echo ${spec%@*} | tr '~' ':'); bl=${spec#*@}
  python3 -I grp2.py "$name" $bl > g_sw_$$.txt || { echo "ERR $spec"; continue; }
  echo "$name x$bl: $(nice -n 15 ./gs64 g_sw_$$.txt $K 0 31 | tail -1)"
done; rm -f g_sw_$$.txt
