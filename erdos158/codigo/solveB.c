// solveB.c -- second, independently written exhaustive search for k-point B_2[2] sets
// {0=a[0]<a[1]<...<a[k-1]=L}  (B_2[2]: every integer has at most two representations a+a', a<=a').
// Differences with solveA: elements are placed in DECREASING order a[k-2], a[k-3], ..., a[1];
// the positions that can still be added are kept as explicit per-level lists (a dead position stays
// dead, so a child's list is a filtered copy of its parent's list); membership is an int array;
// upper bounds coming from the span table are kept incrementally per level.
// The sums are kept in two 256-bit masks: one = sums with >=1 representation, two = sums with 2.
// Pruning (all sound): (i) any m consecutive elements span >= T[m] (T = minimal spans for fewer
// points); (ii) reflection: only sets with a[1] <= L-a[k-2] are searched (a set or its mirror L-A
// always satisfies it); (iii) at least i live positions are needed to place a[i],...,a[1].
// usage: solveB k L [M r] ; table T[1..k-1] on stdin.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 W;
typedef struct { W lo, hi; } S256;
static int K,L,M=1,R=0,T[64],a[64],inbuf[700];
static int *const in=inbuf+200, *const inp=inbuf+200;  // in[z] valid for z in [-200,499]; in[z]=0 outside [0,L]
static int cl[64][128], cn[64], hb[64][64];
static unsigned long long nodes=0,nsol=0,sc=0;
static inline int bit(const S256 *m,int s){ return s<128 ? (int)((m->lo>>s)&1) : (int)((m->hi>>(s-128))&1); }
static inline void setb(S256 *m,int s){ if(s<128) m->lo|=((W)1)<<s; else m->hi|=((W)1)<<(s-128); }
// place a[i]; a[i+1..K-1], a[0] placed; el = mask of placed elements; one/two = sum masks
static void go(int i, W el, S256 one, S256 two){
    int hi=hb[i+1][i];                       // min over placed j>i of a[j]-T[j-i+1]
    int lo=T[i+1];                           // window a[0..i]
    if(i==1){ int g=L-a[K-2]; if(g<hi) hi=g; }
    int n=cn[i]; int *c=cl[i];
    if(n<i) return;
    for(int t=0;t<n;t++){
        int x=c[t];
        if(x>hi) continue;
        if(x<lo) break;
        if(n-t<i) break;
        nodes++;
        a[i]=x;
        if(i==K-3 && M>1){ if((sc++ % (unsigned long long)M)!=(unsigned long long)R) continue; }
        if(i==1){ nsol++; printf("SOL k=%d L=%d [",K,L); for(int j=0;j<K-1;j++) printf("%d,",a[j]); printf("%d]\n",L); continue; }
        // sums created by x: x+e for placed e (incl. 0 and L), and 2x
        S256 nw; nw.lo = el<<x; nw.hi = el>>(128-x); setb(&nw,2*x);
        S256 sat; sat.lo = nw.lo & one.lo; sat.hi = nw.hi & one.hi;      // sums reaching 2 now
        S256 one2, two2; one2.lo=one.lo|nw.lo; one2.hi=one.hi|nw.hi; two2.lo=two.lo|sat.lo; two2.hi=two.hi|sat.hi;
        int ns=0, sl[40];
        { W v=sat.lo; while(v){ uint64_t l=(uint64_t)v; int b = l? __builtin_ctzll(l) : 64+__builtin_ctzll((uint64_t)(v>>64)); sl[ns++]=b; v&=v-1; }
          v=sat.hi;   while(v){ uint64_t l=(uint64_t)v; int b = l? __builtin_ctzll(l) : 64+__builtin_ctzll((uint64_t)(v>>64)); sl[ns++]=128+b; v&=v-1; } }
        in[x]=1;
        uint64_t tw[4]; tw[0]=(uint64_t)two2.lo; tw[1]=(uint64_t)(two2.lo>>64); tw[2]=(uint64_t)two2.hi; tw[3]=(uint64_t)(two2.hi>>64);
        int m=0; int *d=cl[i-1];
        for(int u=t+1;u<n;u++){
            int y=c[u];
            int s1=y+x, s2=2*y;
            if(((tw[s1>>6]>>(s1&63)) | (tw[s2>>6]>>(s2&63))) & 1) continue;
            int dead=0;
            for(int q=0;q<ns;q++) dead |= inp[sl[q]-y];
            if(!dead) d[m++]=y;
        }
        cn[i-1]=m;
        for(int p=1;p<i;p++){ int v=x-T[i-p+1]; int w=hb[i+1][p]; hb[i][p]= v<w? v: w; }
        go(i-1, el|(((W)1)<<x), one2, two2);
        in[x]=0;
    }
}
int main(int argc,char**argv){
    if(argc<3) return 2;
    K=atoi(argv[1]); L=atoi(argv[2]); if(argc>=5){M=atoi(argv[3]);R=atoi(argv[4]);}
    if(K<4||L>120) return 2;
    T[0]=0; for(int m=1;m<K;m++) if(scanf("%d",&T[m])!=1) return 2;
    a[0]=0; a[K-1]=L; in[0]=1; in[L]=1;
    S256 one={0,0}, two={0,0}; setb(&one,0); setb(&one,L); setb(&one,2*L);
    W el=((W)1)|(((W)1)<<L);
    int m=0; for(int y=L-1;y>=1;y--) cl[K-2][m++]=y;
    cn[K-2]=m;
    for(int p=1;p<=K-2;p++) hb[K-1][p]=L-T[K-p];           // window a[p..K-1]
    go(K-2, el, one, two);
    printf("DONE k=%d L=%d M=%d r=%d nodes=%llu sols=%llu\n",K,L,M,R,nodes,nsol);
    return 0;
}
