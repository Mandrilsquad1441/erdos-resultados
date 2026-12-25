// Search K_{n,n} with <=k cross distances inside lattice with form Q(u,v)=a u^2+b uv+c v^2.
// A contains origin; vectors with |u|,|v|<=W; A,B inside [-2W,2W]^2 window around origin.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int qa,qb,qc,W,n,k; 
#define MAXV 512
static int vu[MAXV],vv[MAXV],nv; static int G; // grid side
static unsigned char *inD; // by difference index
static int norms[4096],nn; static int Dn[8];
static int S; // side for points = 4W+1
typedef unsigned long long u64; static int NW;
static u64 *nb[MAXV]; // nb[i] = bitset of points p with p - v_i in V_D
static int bsel[32]; static long long found=0;
static int Q(int u,int v){return qa*u*u+qb*u*v+qc*v*v;}
static int pidx(int u,int v){return (u+2*W)*S+(v+2*W);}
static int popc(u64*x){int c=0;for(int i=0;i<NW;i++)c+=__builtin_popcountll(x[i]);return c;}
static void rec(int depth,int start,u64*cand){
  if(depth==n){ found++; if(found<=2){ printf("FOUND D={"); for(int i=0;i<k;i++)printf("%d ",Dn[i]); printf("} B:"); for(int i=0;i<n;i++)printf(" (%d,%d)",vu[bsel[i]],vv[bsel[i]]); printf(" | Acand:"); for(int p=0;p<S*S;p++) if(cand[p>>6]>>(p&63)&1) printf(" (%d,%d)",p/S-2*W,p%S-2*W); printf("\n"); fflush(stdout);} return; }
  u64 nc[16];
  for(int i=start;i<nv;i++){
    if(nv-i<n-depth) return;
    for(int w=0;w<NW;w++) nc[w]=cand[w]&nb[i][w];
    if(popc(nc)<n) continue;
    bsel[depth]=i; rec(depth+1,i+1,nc); if(found) return;
  }
}
int main(int argc,char**argv){
  qa=atoi(argv[1]);qb=atoi(argv[2]);qc=atoi(argv[3]);W=atoi(argv[4]);n=atoi(argv[5]);k=atoi(argv[6]); int maxnorm=atoi(argv[7]);
  S=4*W+1; NW=(S*S+63)/64; if(NW>16){fprintf(stderr,"too big\n");return 1;}
  nn=0; for(int u=-W;u<=W;u++)for(int v=-W;v<=W;v++){int q=Q(u,v); if(q>0&&q<=maxnorm){int f=0;for(int i=0;i<nn;i++)if(norms[i]==q)f=1; if(!f)norms[nn++]=q;}}
  for(int i=0;i<nn;i++)for(int j=i+1;j<nn;j++)if(norms[j]<norms[i]){int t=norms[i];norms[i]=norms[j];norms[j]=t;}
  for(int i=0;i<MAXV;i++)nb[i]=malloc(8*16);
  int idx[8]; for(int i=0;i<k;i++)idx[i]=i; long long tested=0,hits=0;
  while(1){
    for(int i=0;i<k;i++)Dn[i]=norms[idx[i]];
    // gcd normalisation skipped
    nv=0; for(int u=-W;u<=W;u++)for(int v=-W;v<=W;v++){int q=Q(u,v);int in=0;for(int i=0;i<k;i++)if(q==Dn[i])in=1; if(in){vu[nv]=u;vv[nv]=v;nv++;}}
    if(nv>=n && nv<MAXV){
      for(int i=0;i<nv;i++){ memset(nb[i],0,8*NW); for(int j=0;j<nv;j++){int pu=vu[i]+vu[j],pv=vv[i]+vv[j]; int p=pidx(pu,pv); nb[i][p>>6]|=1ULL<<(p&63);} }
      // note origin: origin - v_i = -v_i in V_D always: included since j with v_j=-v_i gives p=0.
      u64 all[16]; for(int w=0;w<NW;w++)all[w]=~0ULL;
      found=0; rec(0,0,all); tested++; if(found)hits++;
    }
    int t=k-1; while(t>=0&&idx[t]==nn-k+t)t--; if(t<0)break; idx[t]++; for(int j=t+1;j<k;j++)idx[j]=idx[j-1]+1;
  }
  printf("form (%d,%d,%d) W=%d n=%d k=%d maxnorm=%d: norm-sets tested=%lld with K_{n,n}: %lld (nn=%d)\n",qa,qb,qc,W,n,k,maxnorm,tested,hits,nn);
  return 0;
}
