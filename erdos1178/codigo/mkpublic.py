import sys
D='0123456789abcdefghijklmnopqrstuvwxyz'
def rd(s): return [sorted(D.index(c) for c in t) for t in s.split()]
def board(n,rows):
    out=[]
    for a,w in enumerate(rows.split()):
        for b,s in enumerate(w):
            if s!='.': out.append([a,n+b,2*n+int(s,36)])
    return out
def wr(path,n,T):
    with open(path,'w') as f:
        f.write(f"{n}\n"); [f.write(' '.join(map(str,t))+'\n') for t in T]
B=rd('49c 5ad 3be bij 9jk aik 79f 8ag 6bh 4bf 59g 3ah 13c 24d 05e 5ci 3dj 4ek 68c 67d 78e 27i 08j 16k 0df 1eg 2ch 1fi 2gj 0hk fgh 39l 2el 56l')
wr('data/pub22_balsa34.txt',22,B)
W=board(8,'3.76.54. ..4103.6 4650...2 .5.7.014 031.5267 .4237.0. 71.264.. 1..54.23'); wr('data/pub24_wp42.txt',24,W)
B9=board(9,'837..6..0 .840..7.1 ..851..02 1..862..3 .2..873.4 ..3..8045 5..4..816 26..5..87 01234567.'); wr('data/pub27_wp48.txt',27,B9)
B10=board(10,'83...6..04 .840..7.1. ..85..902. 1..862..37 .2..893.4. ..3..80.51 5..4..8162 26.9...87. 01234567.9 .56.0..398'); wr('data/pub30_wp57.txt',30,B10)
B21=rd('49c 5ad 3be bij 9jk aik 79f 8ag 6bh 4bf 59g 3ah 13c 24d 05e 5ci 3dj 4ek 68c 67d 78e 27i 08j 16k 0df 1eg 2ch 1fi 2gj 0hk fgh'); wr('data/pub21_bm31.txt',21,B21)
