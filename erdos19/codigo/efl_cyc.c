// Census of cyclic linear spaces on Z_n and n-colouring of their lines (EFL, dual form).
// A cyclic linear space = translation-invariant family of lines (|L|>=2) covering every pair once.
// Lines of size>=3: full orbits of base blocks with distinct differences, or cosets of a subgroup (order>=3).
// Remaining differences give 2-lines.  We enumerate structures up to translation, keep those canonical
// under multipliers u in Z_n^*, and find an n-colouring (same colour => disjoint lines).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n;
#define MAXB 200000
#define MAXM 64
static int nb; static int bsz[MAXB]; static int bel[MAXB][MAXM]; static u64 bmask[MAXB]; static int bmd[MAXB]; static int bsub[MAXB];
static int *byd[64]; static int nbyd[64];
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static int cmpint(const void*a,const void*b){return *(int*)a-*(int*)b;}
// canonical translate: lexicographically smallest sorted tuple among B-b
static void canon_block(int m,const int*in,int*out){
  int best[MAXM],tmp[MAXM]; int have=0;
  for(int s=0;s<m;s++){ for(int i=0;i<m;i++) tmp[i]=((in[i]-in[s])%n+n)%n; qsort(tmp,m,sizeof(int),cmpint);
    if(!have||memcmp(tmp,best,m*sizeof(int))<0){ int lt=0; if(have){for(int i=0;i<m;i++){if(tmp[i]!=best[i]){lt=tmp[i]<best[i];break;}}} else lt=1; if(lt){memcpy(best,tmp,m*sizeof(int));have=1;} } }
  memcpy(out,best,m*sizeof(int));
}
static int cur[MAXM]; static u64 curmask;
static void gen(int m,int last){
  if(m>=3){ int c[MAXM]; canon_block(m,cur,c); if(memcmp(c,cur,m*sizeof(int))==0){
      if(nb>=MAXB){fprintf(stderr,"MAXB\n");exit(1);} bsz[nb]=m; memcpy(bel[nb],cur,m*sizeof(int)); bmask[nb]=curmask; bsub[nb]=0;
      int md=n; for(int d=1;d<n;d++) if(curmask>>d&1){int e=d<n-d?d:n-d; if(e<md)md=e;} bmd[nb]=md; nb++; } }
  if(m==MAXM) return;
  for(int x=last+1;x<n;x++){ u64 add=0; int ok=1;
    for(int i=0;i<m;i++){ int d1=(x-cur[i])%n, d2=(cur[i]-x+n)%n; if(d1==d2){ok=0;break;}
      u64 b=(1ULL<<d1)|(1ULL<<d2); if((curmask|add)&b){ok=0;break;} add|=b; }
    if(!ok) continue; cur[m]=x; curmask|=add; gen(m+1,x); curmask&=~add; }
}
// ---------------- structure DFS ----------------
static int sel[64], nsel; static int pd[64], npd; static long long nstruct=0, ncanon=0, ncol_eq=0, ncol_gen=0, nfail=0;
static int units[64], nunits;
static FILE *cert;
// encode structure as sorted list of canonical blocks (subgroups are canonical as is) + pair diffs (min rep)
typedef struct { int m; int el[MAXM]; } Blk;
static int cmpblk(const void*a,const void*b){const Blk*x=a,*y=b; if(x->m!=y->m) return y->m-x->m; return memcmp(x->el,y->el,x->m*sizeof(int));}
static int build_code(int u, Blk *out, int *pairs){ // apply multiplier u
  int k=0; for(int i=0;i<nsel;i++){ int b=sel[i]; int t[MAXM]; for(int j=0;j<bsz[b];j++) t[j]=(int)((long long)bel[b][j]*u%n);
    canon_block(bsz[b],t,out[k].el); out[k].m=bsz[b]; k++; }
  qsort(out,k,sizeof(Blk),cmpblk);
  for(int i=0;i<npd;i++){ int a=(int)((long long)pd[i]*u%n); if(a>n-a)a=n-a; pairs[i]=a; } qsort(pairs,npd,sizeof(int),cmpint);
  return k;
}
static int is_canonical(void){
  Blk b0[64],b1[64]; int p0[64],p1[64]; int k=build_code(1,b0,p0);
  for(int ui=0;ui<nunits;ui++){ int u=units[ui]; if(u==1) continue; build_code(u,b1,p1);
    for(int i=0;i<k;i++){ int c; if(b1[i].m!=b0[i].m) c=(b1[i].m>b0[i].m)?-1:1; else c=memcmp(b1[i].el,b0[i].el,b0[i].m*sizeof(int)); // memcmp not lexicographic on ints; use loop
      if(b1[i].m==b0[i].m){ c=0; for(int j=0;j<b0[i].m;j++){ if(b1[i].el[j]!=b0[i].el[j]){ c=b1[i].el[j]<b0[i].el[j]?-1:1; break;} } }
      if(c<0) return 0; if(c>0) goto next; }
    for(int i=0;i<npd;i++){ if(p1[i]!=p0[i]){ if(p1[i]<p0[i]) return 0; else goto next; } }
    next:;
  }
  return 1;
}
// ---------------- colouring ----------------
// orbits: full orbits with base set (blocks or pairs), short ones explicit
static int norb; static int osz[128]; static int oel[128][MAXM]; static int oshort;
static int forb[128][128][1]; // unused
static u64 fdiff[128][128]; // forbidden sigma_i - sigma_j (bitmask over Z_n)
static int sig[128]; static long long eqnodes;
static int order_[128];
static int eq_dfs(int t){
  if(t==norb) return 1; if(++eqnodes>2000000) return -1;
  int i=order_[t];
  for(int s=0;s<n;s++){ int ok=1; for(int q=0;q<t;q++){ int j=order_[q]; int dd=((s-sig[j])%n+n)%n; if(fdiff[i][j]>>dd&1){ok=0;break;} }
    if(!ok) continue; sig[i]=s; int r=eq_dfs(t+1); if(r!=0) return r; if(t==0) break; }
  return 0;
}
// general explicit colouring via DSATUR backtracking
#define MAXL 2200
static int nl; static int lsz[MAXL]; static int lel[MAXL][MAXM]; static u64 lpts[MAXL];
static int col[MAXL]; static long long gnodes; static int tstack[MAXL*64]; static int tsp=0;
static int nadj[MAXL]; static int *adj[MAXL]; static int adjbuf[MAXL*MAXL/2+10];
static u64 usedc[MAXL]; // colours used by neighbours (n<=64)
static int gen_dfs(int done){
  if(done==nl) return 1; if(++gnodes>5000000) return -1;
  // pick uncoloured line with max saturation
  int best=-1,bs=-1,bd=-1; for(int i=0;i<nl;i++) if(col[i]<0){ int s=__builtin_popcountll(usedc[i]); if(s>bs||(s==bs&&nadj[i]>bd)){bs=s;bd=nadj[i];best=i;} }
  if(bs>=n) return 0;
  int maxc=-1; for(int i=0;i<nl;i++) if(col[i]>maxc) maxc=col[i];
  for(int c=0;c<n && c<=maxc+1;c++){ if(usedc[best]>>c&1) continue; col[best]=c; int base=tsp; 
    for(int q=0;q<nadj[best];q++){ int j=adj[best][q]; if(col[j]<0 && !(usedc[j]>>c&1)){ usedc[j]|=1ULL<<c; tstack[tsp++]=j; } }
    int r=gen_dfs(done+1); if(r!=0) return r;
    for(int q=base;q<tsp;q++) usedc[tstack[q]]&=~(1ULL<<c); tsp=base; col[best]=-1; }
  return 0;
}
static void build_lines(void){
  nl=0;
  for(int o=0;o<norb;o++){ int m=osz[o]; // orbit size: if short (subgroup) n/m lines else n lines
    // detect subgroup: set invariant under adding el[1]? we store flag via oshort bitmask array
  }
}

static unsigned long long rs=88172645463325252ULL; static inline unsigned rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return (unsigned)rs;}
static int gam[MAXL][64]; static long long tabu_until[MAXL][64];
static int tabucol(long long maxit){
  // initial: greedy in DSATUR-free simple order, colours mod n
  for(int i=0;i<nl;i++){ u64 u=0; for(int q=0;q<nadj[i];q++){int j=adj[i][q]; if(j<i) u|=1ULL<<col[j];} int c=0; while(c<n && (u>>c&1)) c++; if(c>=n) c=rnd()%n; col[i]=c; }
  for(int i=0;i<nl;i++){ for(int c=0;c<n;c++){gam[i][c]=0; tabu_until[i][c]=0;} }
  for(int i=0;i<nl;i++) for(int q=0;q<nadj[i];q++) gam[i][col[adj[i][q]]]++;
  long long f=0; for(int i=0;i<nl;i++) f+=gam[i][col[i]]; f/=2;
  long long best=f;
  for(long long it=1; it<=maxit && f>0; it++){
    int bv=-1,bc=-1,bd=1<<30,cnt=0;
    for(int v=0;v<nl;v++){ int cv=col[v]; if(gam[v][cv]==0) continue;
      for(int c=0;c<n;c++){ if(c==cv) continue; int d=gam[v][c]-gam[v][cv];
        if(tabu_until[v][c]>it && !(f+d<best)) continue;
        if(d<bd){bd=d;bv=v;bc=c;cnt=1;} else if(d==bd){ cnt++; if(rnd()%cnt==0){bv=v;bc=c;} } } }
    if(bv<0) continue;
    int old=col[bv]; col[bv]=bc; f+=bd;
    for(int q=0;q<nadj[bv];q++){ int j=adj[bv][q]; gam[j][old]--; gam[j][bc]++; }
    tabu_until[bv][old]=it+ (long long)(0.6*f) + rnd()%10;
    if(f<best) best=f;
  }
  return f==0;
}
static int oissub[128];
static void print_orbits(void){ fprintf(cert,"%d;",n); for(int i=0;i<norb;i++){ if(i) fputc(' ',cert); for(int a=0;a<osz[i];a++) fprintf(cert,"%s%d",a?",":"",oel[i][a]); if(oissub[i]) fputc('s',cert); } }
static int check_structure(void){
  // build orbits
  norb=0; int hasshort=0;
  for(int i=0;i<nsel;i++){ int b=sel[i]; osz[norb]=bsz[b]; memcpy(oel[norb],bel[b],bsz[b]*sizeof(int)); oissub[norb]=bsub[b]; if(bsub[b]) hasshort=1; norb++; }
  for(int i=0;i<npd;i++){ osz[norb]=2; oel[norb][0]=0; oel[norb][1]=pd[i]; oissub[norb]=(2*pd[i]==n); if(2*pd[i]==n) hasshort=1; norb++; }
  int ok=0;
  if(!hasshort){
    for(int i=0;i<norb;i++) for(int j=0;j<norb;j++){ fdiff[i][j]=0; if(i==j) continue; for(int a=0;a<osz[i];a++) for(int b=0;b<osz[j];b++){ int d=((oel[i][a]-oel[j][b])%n+n)%n; fdiff[i][j]|=1ULL<<d; } }
    for(int i=0;i<norb;i++) order_[i]=i; // already blocks first (largest first not guaranteed) - sort by size desc
    for(int i=0;i<norb;i++) for(int j=i+1;j<norb;j++) if(osz[order_[j]]>osz[order_[i]]){int t=order_[i];order_[i]=order_[j];order_[j]=t;}
    eqnodes=0; int r=eq_dfs(0); if(r==1){ ok=1; ncol_eq++;
      if(cert){ print_orbits(); fprintf(cert,";E:"); for(int i=0;i<norb;i++) fprintf(cert,"%s%d",i?",":"",sig[i]); fprintf(cert,"\n"); }
      return 1; }
  }
  // explicit lines
  nl=0;
  for(int o=0;o<norb;o++){ int m=osz[o]; int cnt=n; if(oissub[o]) cnt=(m==2)? n/2 : n/m; 
    for(int t=0;t<cnt;t++){ if(nl>=MAXL){fprintf(stderr,"MAXL\n");exit(1);} lsz[nl]=m; lpts[nl]=0; for(int a=0;a<m;a++){ lel[nl][a]=(oel[o][a]+t)%n; lpts[nl]|=1ULL<<lel[nl][a]; } nl++; } }
  int pos=0; for(int i=0;i<nl;i++){ adj[i]=adjbuf+pos; nadj[i]=0; for(int j=0;j<nl;j++) if(j!=i && (lpts[i]&lpts[j])){ if(pos>=(int)(sizeof(adjbuf)/sizeof(int))){fprintf(stderr,"ADJ\n");exit(1);} adjbuf[pos++]=j; nadj[i]++; } }
  int r=0;
  for(int rep=0;rep<5 && r!=1;rep++){ if(tabucol(200000)) r=1; }
  if(r!=1){ for(int i=0;i<nl;i++){col[i]=-1;usedc[i]=0;} gnodes=0; tsp=0; r=gen_dfs(0); }
  if(r==1){ ncol_gen++; if(cert){ print_orbits(); fprintf(cert,";G:"); for(int i=0;i<nl;i++) fputc(48+col[i],cert); fputc('\n',cert); } return 1; }
  nfail++;
  fprintf(stderr,"FAIL/UNDECIDED (r=%d) n=%d:",r,n); for(int i=0;i<norb;i++){ fprintf(stderr," {"); for(int a=0;a<osz[i];a++) fprintf(stderr,"%s%d",a?",":"",oel[i][a]); fprintf(stderr,"}%s",oissub[i]?"s":""); } fprintf(stderr,"\n");
  return 0;
}
static void dfs(int d,u64 used){
  while(d<=n/2 && (used>>d&1)) d++;
  if(d>n/2){ nstruct++; if(is_canonical()){ ncanon++; check_structure(); } return; }
  // option: d is a 2-line difference
  pd[npd++]=d; dfs(d+1, used|(1ULL<<d)|(1ULL<<(n-d))); npd--;
  for(int q=0;q<nbyd[d];q++){ int b=byd[d][q]; if(bmask[b]&used) continue; sel[nsel++]=b; dfs(d+1, used|bmask[b]); nsel--; }
}
int main(int argc,char**argv){
  n=atoi(argv[1]); if(n<4||n>63){fprintf(stderr,"n range\n");return 1;}
  char cmd[512]; if(argc>2){ snprintf(cmd,sizeof cmd,"gzip -c > %s",argv[2]); cert=popen(cmd,"w"); } else cert=NULL;
  nb=0; cur[0]=0; curmask=0; gen(1,0);
  int nblocks=nb;
  // subgroups of order h>=3
  for(int h=3;h<=n;h++) if(n%h==0){ int g=n/h; if(nb>=MAXB) exit(1); bsz[nb]=h; for(int i=0;i<h;i++) bel[nb][i]=i*g; u64 m=0; for(int i=1;i<h;i++) m|=1ULL<<(i*g); bmask[nb]=m; bmd[nb]=g; bsub[nb]=1; nb++; }
  for(int d=0;d<64;d++){ nbyd[d]=0; byd[d]=malloc(sizeof(int)*(nb+1)); }
  for(int b=0;b<nb;b++){ int d=bmd[b]; byd[d][nbyd[d]++]=b; }
  nunits=0; for(int u=1;u<n;u++) if(gcd(u,n)==1) units[nunits++]=u;
  nsel=0;npd=0; dfs(1,0);
  printf("n=%d baseblocks=%d subgroups=%d structures(up to translation)=%lld canonical(up to multipliers)=%lld equivariant=%lld general=%lld fail=%lld\n",n,nblocks,nb-nblocks,nstruct,ncanon,ncol_eq,ncol_gen,nfail);
  if(cert) pclose(cert);
  return nfail?2:0;
}
