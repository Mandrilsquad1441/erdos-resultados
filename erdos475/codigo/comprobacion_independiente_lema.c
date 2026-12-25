/* Coordinator's own check of the finite lemma of #475 (p=61), written without reading the lane's programs.
   fam A: subsets X of Q (squares) with sum 1, region U_i. fam B: subsets of N u {1} with sum 1, region W_i.
   A path of X in R: ordering x_1..x_r with partial sums s_1..s_{r-1} distinct and in R (s_r = 1 automatically).
   For every set and every partition, search for a path (randomised DFS, restarts, node limits; exhaustive for small sets);
   every path found is replayed by a separate check before it counts.
   Usage: lem475 A|B part nparts partitions.txt outprefix                                          */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define P 61
typedef uint64_t u64;
static u64 REG[5]; static int ground[32], g; static int el[32], r; static int ord[32], best[32];
static u64 rng=88172645463325252ULL; static inline u64 xr(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return rng;}
static long nodes, limit;
static int dfs(int d,int pos,u64 vis,unsigned used,u64 R){
  if(d==r-1){ for(int k=0;k<r;k++) if(!(used>>k&1)){best[d]=el[k];return 1;} }
  if(++nodes>limit) return 0;
  /* pruning: some unused x must have 1-x free in R (penultimate position) */
  u64 freeR=R&~vis; int okp=0; for(int k=0;k<r;k++) if(!(used>>k&1)){int q=(1-el[k]+P)%P; if(freeR>>q&1){okp=1;break;}} if(!okp) return 0;
  int start=xr()%r;
  for(int t=0;t<r;t++){int k=(start+t)%r; int kk=ord[k]; if(used>>kk&1)continue; int np=(pos+el[kk])%P;
     if(!(freeR>>np&1))continue; best[d]=el[kk];
     if(dfs(d+1,np,vis|(1ULL<<np),used|(1u<<kk),R)) return 1; if(nodes>limit) return 0;}
  return 0;}
static int replay(u64 R){ /* independent check of best[0..r-1] */
  int s=0; u64 seen=0; int cnt[P]={0}; for(int k=0;k<r;k++){cnt[best[k]]++;} for(int k=0;k<r;k++){ if(cnt[el[k]]!=1) return 0; }
  for(int k=0;k<r;k++){ s=(s+best[k])%P; if(k<r-1){ if(!(R>>s&1)) return 0; if(seen>>s&1) return 0; seen|=1ULL<<s; } else if(s!=1) return 0; }
  return 1;}
static int haspath(u64 R){
  if(r==1) return el[0]==1;
  if(r-1>__builtin_popcountll(R)) return 0;
  int tight = (r-1 >= __builtin_popcountll(R)-2);
  int attempts = tight?400:12; long lim = r<=9? 50000000L : (tight? 2000000L: 3000);
  for(int a=0;a<attempts;a++){
    for(int k=0;k<r;k++)ord[k]=k; for(int k=r-1;k>0;k--){int j=xr()%(k+1);int t=ord[k];ord[k]=ord[j];ord[j]=t;}
    nodes=0; limit=(a==attempts-1)? lim*20 : lim;
    if(dfs(0,0,0,0,R)){ if(replay(R)) return 1; fprintf(stderr,"REPLAY FAILED\n"); return 0; }
    if(r<=9 && nodes<=limit) return 0; /* exhaustive search finished without a path */
  }
  return 0;}
int main(int argc,char**argv){
  char fam=argv[1][0]; int part=atoi(argv[2]), nparts=atoi(argv[3]); FILE*pf=fopen(argv[4],"r"); char hex[64];
  u64 ALL=0; for(int v=2;v<P;v++) ALL|=1ULL<<v;
  for(int i=0;i<5;i++){ if(fscanf(pf,"%63s",hex)!=1) return 1; u64 U=strtoull(hex,0,16); U&=ALL; REG[i]= fam=='A'? U : (ALL&~U); }
  int isq[P]={0}; for(int x=1;x<P;x++) isq[(x*x)%P]=1;
  g=0; for(int v=1;v<P;v++){ if(fam=='A'? isq[v] : (!isq[v]||v==1)) ground[g++]=v; }
  int tb=0; while((1<<tb)<nparts) tb++;
  char fn[512]; sprintf(fn,"%s_%c_%d.bin",argv[5],fam,part); FILE*out=fopen(fn,"wb");
  static long cnt[40][32]; long total=0, minpop=9;
  int low=g-tb; 
  unsigned prefix=part; int s0=0; for(int b=0;b<tb;b++) if(prefix>>b&1) s0=(s0+ground[low+b])%P;
  unsigned gray=0; int s=s0;
  for(unsigned long it=0; it < (1UL<<low); it++){
    if(it){ int b=__builtin_ctzl(it); gray^=1u<<b; if(gray>>b&1) s=(s+ground[b])%P; else s=(s-ground[b]+P)%P; }
    if(s!=1) continue;
    unsigned mask = gray | (prefix<<low);
    r=0; for(int k=0;k<g;k++) if(mask>>k&1) el[r++]=ground[k];
    int key=0; for(int i=0;i<5;i++) if(haspath(REG[i])) key|=1<<i;
    cnt[r][key]++; total++; int pc=__builtin_popcount(key); if(pc<minpop)minpop=pc;
    if(pc<=3){ unsigned char rec[6]; memcpy(rec,&mask,4); rec[4]=key; rec[5]=r; fwrite(rec,1,6,out); }
  }
  fclose(out);
  sprintf(fn,"%s_%c_%d.cnt",argv[5],fam,part); FILE*co=fopen(fn,"w");
  for(int a=0;a<40;a++)for(int k=0;k<32;k++) if(cnt[a][k]) fprintf(co,"%c %d %d %ld\n",fam,a,k,cnt[a][k]);
  fprintf(co,"TOTAL %c %d %ld minpop %ld\n",fam,part,total,minpop); fclose(co);
  return 0;}
