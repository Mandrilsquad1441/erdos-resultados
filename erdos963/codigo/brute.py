import sys, itertools
def dissociated(B):
    sums=set([0])
    for b in B:
        new={x+b for x in sums}
        if new & sums: return False
        sums |= new
    return True
S=list(range(1,int(sys.argv[1])+1)); j=int(sys.argv[2])
print(sum(1 for B in itertools.combinations(S,j) if dissociated(B)))
