// Top-down DFS: r disjoint intervals in [1,N], each of length >= d (and <= L), product a perfect square.
// Root: the top interval (prime-free). Then repeatedly: q = largest prime of odd parity; pick an interval
// containing a multiple of q, disjoint from the chosen ones. Last interval by hash lookup.
// usage: dfs N d L r [maxsol] [n6min] [n6max]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 16
static int N,d,L,R; static int *spf,*np,*pidx,*primes,npr; static uint64_t *key,*h; 
typedef struct{uint64_t w[W];}bs;
static bs *pv; // prefix parity bitsets
static uint64_t T,*tk; static uint32_t *tv;
static int ia[64],ib[64],nch; static long long nodes=0,sols=0,maxsol=1000000000LL;
static char *used; // used[m]=1 if m in chosen interval
static uint64_t sm(uint64_t *s){uint64_t z=(*s+=0x9E3779B97F4A7C15ULL);z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL;z=(z^(z>>27))*0x94D049BB133111EBULL;return z^(z>>31);}
static int topbit(const bs*x){for(int i=W-1;i>=0;i--) if(x->w[i]) return i*64+63-__builtin_clzll(x->w[i]); return -1;}
static void report(){ sols++; int mn=1<<30; int o[64]; for(int i=0;i<nch;i++)o[i]=i; for(int i=0;i<nch;i++)for(int j=i+1;j<nch;j++) if(ia[o[j]]<ia[o[i]]){int t=o[i];o[i]=o[j];o[j]=t;}
  for(int i=0;i<nch;i++){int l=ib[i]-ia[i]; if(l<mn)mn=l;} printf("%d ",mn); for(int i=0;i<nch;i++) printf(" [%d,%d]",ia[o[i]]+1,ib[o[i]]); printf("\n"); fflush(stdout); if(sols>=maxsol) exit(0);}
static void rec(bs cur,uint64_t H,int j,int top){ // j intervals remaining, all inside [1,top]
  nodes++;
  if(j==1){
    uint64_t i=(H*0x9E3779B97F4A7C15ULL)>>40; i&=T-1;
    while(tv[i]!=0xffffffffu){ if(tk[i]==H){ int a=tv[i]>>16,b=tv[i]&65535; if(b<=top){ int ok=1; for(int m=a+1;m<=b;m++) if(used[m]){ok=0;break;} if(ok){ia[nch]=a;ib[nch]=b;nch++;report();nch--;} } } i=(i+1)&(T-1);} 
    return; }
  int t=topbit(&cur); if(t<0) return; // parity zero with j>=2 remaining: skip (would need a square sub-family)
  int q=primes[t];
  for(int mq=q;mq<=top;mq+=q){ if(used[mq]) continue;
    // interval (a,b] containing mq: a<mq<=b
    for(int a=mq-1;a>=0 && mq-a<=L;a--){ if(used[a+1]) break; 
      if(a+1>=2 && spf[a+1]==a+1 && 2*(a+1)>top+0 && 0) break;
      for(int b=(mq>a+d?mq:a+d); b<=top && b-a<=L; b++){
        // check (mq..b] free
        int ok=1; for(int m=(b==((mq>a+d?mq:a+d))?mq:b); m<=b; m++) if(used[m]){ok=0;break;}
        if(!ok) break;
        bs nx; for(int i=0;i<W;i++) nx.w[i]=cur.w[i]^pv[a].w[i]^pv[b].w[i];
        int t2=topbit(&nx);
        if(t2>=0){ int q2=primes[t2]; if(j-1==0) continue; int fr=0; for(int m=q2;m<=top;m+=q2) if(!used[m] && !(m>a&&m<=b)){fr=1;break;} if(!fr) continue; }
        else if(j-1>0) continue;
        for(int m=a+1;m<=b;m++) used[m]=1; ia[nch]=a;ib[nch]=b;nch++;
        if(j-1==0) report(); else rec(nx,H^h[a]^h[b],j-1,top);
        nch--; for(int m=a+1;m<=b;m++) used[m]=0;
      }
    }
  }
}
int main(int argc,char**argv){
  N=atoi(argv[1]); d=atoi(argv[2]); L=atoi(argv[3]); R=atoi(argv[4]); if(argc>5) maxsol=atoll(argv[5]);
  int n6min=argc>6?atoi(argv[6]):2*d, n6max=argc>7?atoi(argv[7]):N;
  spf=calloc(N+1,sizeof(int)); key=calloc(N+1,8); h=calloc(N+1,8); np=calloc(N+2,sizeof(int)); pidx=calloc(N+1,sizeof(int)); primes=calloc(N+1,sizeof(int)); used=calloc(N+2,1);
  uint64_t seed=777;
  for(int i=2;i<=N;i++) if(!spf[i]){ key[i]=sm(&seed); pidx[i]=npr; primes[npr++]=i; for(int j=i;j<=N;j+=i) if(!spf[j]) spf[j]=i; }
  if(npr>W*64){fprintf(stderr,"too many primes\n");return 1;}
  pv=calloc(N+1,sizeof(bs));
  for(int n=1;n<=N;n++){ pv[n]=pv[n-1]; uint64_t s=0; int m=n; while(m>1){int p=spf[m],e=0; while(m%p==0){m/=p;e++;} if(e&1){ s^=key[p]; pv[n].w[pidx[p]>>6]^=1ULL<<(pidx[p]&63);} } h[n]=h[n-1]^s; }
  { int nx=N+1; for(int x=N;x>=0;x--){ np[x]=nx; if(x>=2&&spf[x]==x) nx=x; } }
  uint64_t cnt=0; for(int a=0;a+d<=N;a++) for(int b=a+d;b<=N&&b-a<=L;b++) cnt++;
  T=1; while(T<2*cnt) T<<=1; tk=malloc(T*8); tv=malloc(T*4); memset(tv,0xff,T*4);
  for(int a=0;a+d<=N;a++) for(int b=a+d;b<=N&&b-a<=L;b++){ uint64_t k=h[a]^h[b]; uint64_t i=(k*0x9E3779B97F4A7C15ULL)>>40; i&=T-1; while(tv[i]!=0xffffffffu) i=(i+1)&(T-1); tk[i]=k; tv[i]=(uint32_t)a*65536u+b; }
  for(int n6=n6min;n6<=n6max;n6++) for(int n5=n6-d;n5>=0;n5--){
    if(np[n5]<=n6) break; if(2*(n5+1)<=n6) break; if(n6-n5>L) break;
    bs cur; for(int i=0;i<W;i++) cur.w[i]=pv[n5].w[i]^pv[n6].w[i];
    for(int m=n5+1;m<=n6;m++) used[m]=1; ia[0]=n5; ib[0]=n6; nch=1;
    rec(cur,h[n5]^h[n6],R-1,n5);
    for(int m=n5+1;m<=n6;m++) used[m]=0;
  }
  fprintf(stderr,"N=%d d=%d L=%d r=%d nodes=%lld sols=%lld\n",N,d,L,R,nodes,sols);
  return 0;
}
