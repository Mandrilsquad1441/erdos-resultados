import sys
# usage: bestkeep.py logfile out_keepfile  -> takes the last line with KEEP: (best or FINAL)
lines=[l for l in open(sys.argv[1]) if 'KEEP:' in l]
k=lines[-1].split('KEEP:')[1].split()
open(sys.argv[2],'w').write(' '.join(k)); print(sys.argv[2],len(k))
