// dcov.c: for G = Z_a x| Z_b (x,y)(x',y')=(x+r^y x', y+y'), find D (|D|=k, e in D) with D^{-1}D = G.
// usage: dcov a b r k [maxsol]
#include <stdio.h>
#include <stdlib.h>
static int a,b,r,k,v; static int mul[128][128],inv[128]; static int D[16]; static int cnt[128]; static long nsol=0,maxsol=1; static int dup,maxdup;
static void out(void){ nsol++; printf("D:"); for(int i=0;i<k;i++)printf(" (%d,%d)",D[i]/b,D[i]%b); printf("  idx:"); for(int i=0;i<k;i++)printf(" %d",D[i]); printf("\n"); }
static void rec(int sz,int start){
  if(sz==k){ out(); return; }
  for(int g=start;g<v&&nsol<maxsol;g++){
    int ok=1,i; int added=0;
    for(i=0;i<sz;i++){ int p=mul[inv[D[i]]][g], q=mul[inv[g]][D[i]]; if(cnt[p]++) dup++; if(cnt[q]++) dup++; added++; if(dup>maxdup){ok=0; i++; break;} }
    if(ok){ D[sz]=g; rec(sz+1,g+1); }
    for(int j=0;j<i;j++){ int p=mul[inv[D[j]]][g], q=mul[inv[g]][D[j]]; if(--cnt[q]) dup--; if(--cnt[p]) dup--; }
  }
}
int main(int argc,char**argv){ a=atoi(argv[1]);b=atoi(argv[2]);r=atoi(argv[3]);k=atoi(argv[4]); if(argc>5)maxsol=atol(argv[5]); v=a*b;
  int rp[64]; rp[0]=1%a; for(int y=1;y<=b;y++) rp[y]=(rp[y-1]*r)%a; if(rp[b]!=1%a){ printf("bad r\n"); return 2; }
  for(int g=0;g<v;g++)for(int h=0;h<v;h++){ int x=g/b,y=g%b,x2=h/b,y2=h%b; mul[g][h]=((x+rp[y]*x2)%a)*b+(y+y2)%b; }
  for(int g=0;g<v;g++)for(int h=0;h<v;h++) if(mul[g][h]==0) inv[g]=h;
  maxdup=k*(k-1)-(v-1); if(maxdup<0){printf("impossible count\n");return 1;}
  D[0]=0; rec(1,1); printf("G=Z%d x|_%d Z%d order %d k=%d: %ld solution(s) found (cap %ld)\n",a,r,b,v,k,nsol,maxsol); return 0; }
