// alpha of hypergraph (hs2 input format, lines = triples), V<=128: max independent set size
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 m128;
#define B(i) (((m128)1)<<(i))
static int V,L; static signed char partner[128][128];
static inline int pc(m128 x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
static inline int ctz(m128 x){uint64_t lo=(uint64_t)x; return lo?__builtin_ctzll(lo):64+__builtin_ctzll((uint64_t)(x>>64));}
static int best=0; static m128 bestI=0;
static void rec(m128 I,int isz,m128 C){
    if(isz>best){best=isz;bestI=I;}
    if(isz+pc(C)<=best) return;
    if(!C) return;
    int x=ctz(C); m128 C2=C&~B(x);
    m128 F=0,t=I; while(t){int a=ctz(t);t&=t-1;int b=partner[x][a]; if(b>=0)F|=B(b);}
    rec(I|B(x),isz+1,C2&~F);
    rec(I,isz,C2);
}
int main(){
    if(scanf("%d %d",&V,&L)!=2) return 1; memset(partner,-1,sizeof partner);
    for(int i=0;i<L;i++){int k,a,b,c; scanf("%d %d %d %d",&k,&a,&b,&c); partner[a][b]=partner[b][a]=c;partner[a][c]=partner[c][a]=b;partner[b][c]=partner[c][b]=a;}
    m128 all=0; for(int i=0;i<V;i++) all|=B(i);
    rec(0,0,all); printf("V=%d L=%d alpha=%d set:",V,L,best); for(int i=0;i<V;i++) if(bestI>>i&1) printf(" %d",i); printf("\n");
    return 0;
}
