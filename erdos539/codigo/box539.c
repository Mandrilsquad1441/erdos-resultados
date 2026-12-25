// box539.c -- completeness test for a539's level lists.  Enumerates (DFS with pruning |Q|<=q) every
// subset of the exponent box {0..k1}x...x{0..kd}, computes its quotient pattern directly from the
// vectors (x-y)^+, and checks that the pattern (canonical key mod transpose) is in the stored list
// of its size.  Any miss would be a realizable pattern that the enumeration lost.
// usage: box539 q nmin nmax prefix k1 ... kd
#define NO_MAIN
#include "a539.c"
static int bd, bk[8], U, BQ, NMIN, NMX; static int pt[4096][8]; static int *code; static int qcnt[1<<16]; static int nq;
static int sel[MAXN]; static KSet lev[MAXN+1]; static KSet seen[MAXN+1];
static long long checked[MAXN+1], missing[MAXN+1], nodes;
static void check(int c){
  // labels: map quotient code -> label id
  int idmap[64]; int ncode[64]; int nid=1; unsigned char M[MAXN][MAXN];
  for(int i=0;i<c;i++) for(int j=0;j<c;j++){ int cd=code[sel[i]*U+sel[j]]; if(cd==0){ M[i][j]=0; continue; }
      int id=-1; for(int t=1;t<nid;t++) if(ncode[t]==cd){ id=t; break; } if(id<0){ id=nid; ncode[nid++]=cd; } M[i][j]=id; }
  (void)idmap;
  unsigned char key[128]; int self=canon_key(M,c,key);
  checked[c]++;
  if(ks_insert(&seen[c],key,self)){
    // first time this pattern is met: look it up
    uint64_t h=hkey(key,lev[c].kl)&(lev[c].tcap-1); int found=0;
    while(lev[c].tab[h]!=0xffffffffu){ if(!memcmp(lev[c].keys+(size_t)lev[c].tab[h]*lev[c].kl,key,lev[c].kl)){found=1;break;} h=(h+1)&(lev[c].tcap-1); }
    if(!found){ missing[c]++; if(missing[c]<=5){ printf("MISSING n=%d:",c); for(int i=0;i<c;i++){ printf(" ("); for(int t=0;t<bd;t++) printf("%d%s",pt[sel[i]][t],t<bd-1?",":""); printf(")"); } printf("\n"); } }
  }
}
static void go(int pos,int c){
  nodes++;
  if(c>=NMIN) check(c);
  if(c==NMX) return;
  for(int p=pos;p<U;p++){
    int added[2*MAXN],na=0,ok=1;
    for(int i=0;i<c&&ok;i++){ int s=sel[i]; int c1=code[p*U+s],c2=code[s*U+p];
      if(qcnt[c1]++==0) nq++; added[na++]=c1; if(qcnt[c2]++==0) nq++; added[na++]=c2; if(nq>BQ) ok=0; }
    if(ok){ sel[c]=p; go(p+1,c+1); }
    for(int i=0;i<na;i++) if(--qcnt[added[i]]==0) nq--;
  }
}
int main(int argc,char**argv){
  BQ=atoi(argv[1]); NMIN=atoi(argv[2]); NMX=atoi(argv[3]); const char*pre=argv[4]; bd=argc-5; for(int i=0;i<bd;i++) bk[i]=atoi(argv[5+i]);
  Q=BQ;
  for(int n=NMIN;n<=NMX;n++){ char fn[512]; snprintf(fn,sizeof fn,"%s_q%d_n%d.bin",pre,BQ,n); FILE*f=fopen(fn,"rb"); if(!f){ fprintf(stderr,"no %s\n",fn); return 1; }
    ks_init(&lev[n],keylen(n)); ks_init(&seen[n],keylen(n)); unsigned char key[128]; while(fread(key,1,keylen(n),f)==(size_t)keylen(n)) ks_insert(&lev[n],key,0); fclose(f); }
  U=1; for(int i=0;i<bd;i++) U*=bk[i]+1;
  for(int u=0;u<U;u++){ int t=u; for(int i=0;i<bd;i++){ pt[u][i]=t%(bk[i]+1); t/=bk[i]+1; } }
  code=malloc(sizeof(int)*U*U);
  for(int u=0;u<U;u++) for(int v=0;v<U;v++){ int cd=0,m=1; for(int i=0;i<bd;i++){ int df=pt[u][i]-pt[v][i]; if(df<0)df=0; cd+=df*m; m*=bk[i]+1; } code[u*U+v]=cd; }
  if(U>65536) die("box too big");
  qcnt[0]=1; nq=1; go(0,0);
  printf("box q=%d",BQ); for(int i=0;i<bd;i++) printf(" %d",bk[i]); printf(" nodes=%lld\n",nodes);
  if(getenv("DUMP")) for(int n=NMIN;n<=NMX;n++){ char fn[600]; snprintf(fn,sizeof fn,"%s_n%d.bin",getenv("DUMP"),n); FILE*f=fopen(fn,"wb"); fwrite(seen[n].keys,seen[n].kl,seen[n].n,f); fclose(f); }
  for(int n=NMIN;n<=NMX;n++) printf("  n=%d subsets=%lld distinct_patterns=%zu (of %zu stored) missing=%lld\n",n,checked[n],seen[n].n,lev[n].n,missing[n]);
  return 0;
}
