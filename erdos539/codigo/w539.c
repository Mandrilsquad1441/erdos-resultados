// w539.c -- for each pattern in a level file of a539 (packed canonical keys), compute the usable
// extreme rays by double description (code path of b539.c) and print an explicit realization:
// one coordinate (prime) per usable ray, x_i[t] = c_t(L(i,0)) - c_t(L(0,i)) shifted to be >= 0.
// Output line per pattern: "P <k> <labels...k*k>" then "X <d> <k*d exponents>".
// usage: w539 k file.bin
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MN 16
#define MQ 12
typedef long long ll;
static void fatal(const char*s){ fprintf(stderr,"FATAL %s\n",s); exit(3); }
static ll mul(ll a,ll b){ ll r; if(__builtin_mul_overflow(a,b,&r)) fatal("mul"); return r; }
static ll sub(ll a,ll b){ ll r; if(__builtin_sub_overflow(a,b,&r)) fatal("sub"); return r; }
static ll gabs(ll a){ return a<0?-a:a; }
static ll g2(ll a,ll b){ a=gabs(a); b=gabs(b); while(b){ ll t=a%b; a=b; b=t;} return a; }
static void prim(ll*v,int n){ ll g=0; for(int i=0;i<n;i++) g=g2(g,v[i]); if(g>1) for(int i=0;i<n;i++) v[i]/=g; }
#define MAXE 160
#define MAXVAR (MN+MQ)
#define MAXG 4096
static ll Gs[2][MAXG][MQ];
static ll U[MAXG][MQ]; static int NU;
static int rays(unsigned char lab[MN][MN], int m, int r){
  int nv=r-1, nf=m-1, NV=nf+nv; NU=0;
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++) if(lab[i][j]==lab[j][i]) return 0;
  if(nv==0) return 1;
  static ll E[MAXE][MAXVAR]; int ne=0;
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++){ int a=lab[i][j], b=lab[j][i]; ll*e=E[ne++]; memset(e,0,sizeof(ll)*MAXVAR);
    if(i>0) e[i-1]+=1; if(j>0) e[j-1]-=1; if(a) e[nf+a-1]-=1; if(b) e[nf+b-1]+=1; }
  int row=0;
  for(int col=0;col<nf && row<ne;col++){ int piv=-1; for(int t=row;t<ne;t++) if(E[t][col]){piv=t;break;} if(piv<0) continue;
    if(piv!=row) for(int c=0;c<NV;c++){ ll x=E[row][c]; E[row][c]=E[piv][c]; E[piv][c]=x; }
    for(int t=0;t<ne;t++) if(t!=row && E[t][col]){ ll a=E[row][col], b=E[t][col]; for(int c=0;c<NV;c++) E[t][c]=sub(mul(E[t][c],a),mul(E[row][c],b)); prim(E[t],NV); }
    row++; }
  int nce=0; static ll CE[MAXE][MQ];
  for(int t=row;t<ne;t++){ int any=0; for(int c=0;c<nv;c++){ CE[nce][c]=E[t][nf+c]; if(CE[nce][c]) any=1; } if(any) nce++; }
  int cur=0, ng=0; for(int a=0;a<nv;a++){ memset(Gs[cur][ng],0,sizeof(ll)*MQ); Gs[cur][ng][a]=1; ng++; }
  for(int t=0;t<nce;t++){ ll*eq=CE[t]; int nn=0, nx=1-cur; static ll dot[MAXG];
    for(int g=0;g<ng;g++){ ll s=0; for(int a=0;a<nv;a++) s+=mul(eq[a],Gs[cur][g][a]); dot[g]=s; }
    for(int g=0;g<ng;g++) if(dot[g]==0) memcpy(Gs[nx][nn++],Gs[cur][g],sizeof(ll)*MQ);
    for(int p=0;p<ng;p++) if(dot[p]>0) for(int q=0;q<ng;q++) if(dot[q]<0){ if(nn>=MAXG) fatal("MAXG"); ll*w=Gs[nx][nn];
      for(int a=0;a<nv;a++) w[a]=sub(mul(dot[p],Gs[cur][q][a]),mul(dot[q],Gs[cur][p][a])); for(int a=nv;a<MQ;a++) w[a]=0; prim(w,nv); nn++; }
    static uint32_t sp[MAXG]; for(int g=0;g<nn;g++){ uint32_t s=0; for(int a=0;a<nv;a++) if(Gs[nx][g][a]) s|=1u<<a; sp[g]=s; }
    int keep=0; for(int g=0;g<nn;g++){ int red=0; for(int h=0;h<nn&&!red;h++){ if(h==g) continue; if((sp[h]&sp[g])==sp[h]&&sp[h]!=sp[g]) red=1; else if(sp[h]==sp[g]&&h<g) red=1; }
      if(!red){ if(keep!=g) memcpy(Gs[nx][keep],Gs[nx][g],sizeof(ll)*MQ); sp[keep]=sp[g]; keep++; } }
    ng=keep; cur=nx; if(!ng) break; }
  uint32_t adj[MQ]={0}; for(int i=0;i<m;i++) for(int j=i+1;j<m;j++){ int a=lab[i][j], b=lab[j][i]; if(a&&b){ adj[a-1]|=1u<<(b-1); adj[b-1]|=1u<<(a-1);} }
  for(int g=0;g<ng;g++){ uint32_t s=0; for(int a=0;a<nv;a++) if(Gs[cur][g][a]) s|=1u<<a; int ok=1; for(int a=0;a<nv;a++) if((s>>a&1)&&(adj[a]&s)) ok=0;
    if(ok) memcpy(U[NU++],Gs[cur][g],sizeof(ll)*MQ); }
  return 1;
}
int main(int argc,char**argv){
  int k=atoi(argv[1]); FILE*f=fopen(argv[2],"rb"); if(!f) fatal("open"); int kl=(k*(k-1)+1)/2; if(k==1) kl=1;
  unsigned char key[256]; long cnt=0;
  while(fread(key,1,kl,f)==(size_t)kl){
    unsigned char M[MN][MN]; memset(M,0,sizeof M); int pos=0, mx=0;
    for(int m=1;m<k;m++) for(int t=0;t<m;t++){ M[m][t]=(key[pos>>1]>>((pos&1)*4))&15; pos++; M[t][m]=(key[pos>>1]>>((pos&1)*4))&15; pos++; }
    for(int i=0;i<k;i++) for(int j=0;j<k;j++) if(M[i][j]>mx) mx=M[i][j];
    if(!rays(M,k,mx+1)) fatal("pattern has a symmetric pair");
    printf("P %d",k); for(int i=0;i<k;i++) for(int j=0;j<k;j++) printf(" %d",M[i][j]); printf("\n");
    printf("X %d",NU);
    for(int i=0;i<k;i++) for(int t=0;t<NU;t++){ ll mn=0; for(int j=0;j<k;j++){ ll v=(M[j][0]?U[t][M[j][0]-1]:0)-(M[0][j]?U[t][M[0][j]-1]:0); if(v<mn) mn=v; }
      ll v=(M[i][0]?U[t][M[i][0]-1]:0)-(M[0][i]?U[t][M[0][i]-1]:0); printf(" %lld",v-mn); }
    printf("\n"); cnt++;
  }
  fprintf(stderr,"%ld patterns\n",cnt); return 0;
}
