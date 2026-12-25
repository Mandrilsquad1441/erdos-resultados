// centres.c -- Program S1 (sparse part).
// Smooth-centre lemma: every k-bad window [n, n+P_k) contains exactly one
// multiple R of P_k, and omega(R) = k forces R = p_1^a_1 ... p_k^a_k, a_i >= 1.
// For each such centre R with Rlo <= R <= Rhi this program looks for
//   a right witness R+d  (1 <= d <= P_k/2) and a left witness R-d (1 <= d <= P_k/2)
// each with omega >= k+1.  If both exist, no window of length P_k containing R
// is bad (any such window contains R-u or R+v because u+v <= P_k).
// Witness test for V = R +- d where d = j*P_k/q (q one of p_1..p_k, q not | j):
//   the primes p_i != q divide V (k-1 of them) and no other prime <= p_k does;
//   then we need two more primes: either two primes in (p_k, B] dividing V,
//   or one such prime and a cofactor > 1 after removing all primes <= B.
// Centres with a missing witness are printed as FAIL lines for exact treatment.
// Usage: ./centres k Rlo Rhi B
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static int k; static u64 P; static u64 sp[16]; // first k primes
static u128 Rlo, Rhi; static int nq; static uint32_t q[4000];
static int nd; static u64 dv[400]; static int dq[400]; // candidate d values (ascending) and their missing prime index
static uint32_t *needR, *needL; // needR[c*nq+i] = (-d) mod q_i ; needL = (+d) mod q_i
static uint32_t rr[17][4000]; // residues of current t*P mod q_i at each depth
static u64 ncent=0, nfail=0, nco=0, nco_ok=0; static u64 sumdR=0,sumdL=0; static u64 maxdR=0,maxdL=0;
static u64 hashc=1469598103934665603ULL;

static u128 parse128(const char*s){ u128 v=0; while(*s){ if(*s>='0'&&*s<='9') v=v*10+(*s-'0'); s++;} return v; }
static void print128(FILE*f,u128 v){ char b[64]; int i=63; b[i]=0; if(v==0){fputc('0',f);return;} while(v){ b[--i]='0'+(int)(v%10); v/=10;} fputs(b+i,f); }

// cofactor test: V divisible by the k-1 small primes != q (exactly those <= p_k), and by found trial primes
static int cofactor_gt1(u128 V, int miss, const uint32_t*res, const uint32_t*need){
  for(int i=0;i<k;i++){ if(i==miss) continue; u64 p=sp[i]; while(V%p==0) V/=p; }
  for(int i=0;i<nq;i++) if(res[i]==need[i]){ u64 p=q[i]; while(V%p==0) V/=p; }
  return V>1;
}
// returns 1 if a witness found on this side; *dout = d
static int side(u128 R, const uint32_t*res, uint32_t*need, int sign, u64*dout){
  for(int c=0;c<nd;c++){
    const uint32_t*nn=need+(size_t)c*nq; int cnt=0;
    for(int i=0;i<nq;i++){ if(res[i]==nn[i]){ cnt++; if(cnt>=2) break; } }
    if(cnt>=2){ *dout=dv[c]; return 1; }
    if(cnt==1){ nco++; u128 V = sign>0? R+dv[c] : R-dv[c];
      if(cofactor_gt1(V,dq[c],res,nn)){ nco_ok++; *dout=dv[c]; return 1; } }
  }
  return 0;
}
static void visit(u128 R, int depth){
  if(R<Rlo) return;
  ncent++;
  u64 dr=0, dl=0;
  int okR = side(R, rr[depth], needR, +1, &dr);
  int okL = side(R, rr[depth], needL, -1, &dl);
  if(!(okR&&okL)){ nfail++; printf("FAIL "); print128(stdout,R); printf(" okR=%d okL=%d\n",okR,okL); }
  else { sumdR+=dr; sumdL+=dl; if(dr>maxdR)maxdR=dr; if(dl>maxdL)maxdL=dl; }
  // order-independent hash of (R mod 2^64, dr, dl)
  u64 x=(u64)R ^ (dr*0x9E3779B97F4A7C15ULL) ^ (dl*0xC2B2AE3D27D4EB4FULL); x^=x>>31; x*=0xBF58476D1CE4E5B9ULL; x^=x>>29;
  hashc += x;
}
// enumerate exponents e_i >= 0 of p_i on top of P (so a_i = e_i+1)
static void rec(int i, u128 t){
  if(i==k){ visit(t, k); return; }
  // at depth i we hold residues of t in rr[i]
  u64 p=sp[i]; u128 v=t;
  memcpy(rr[i+1], rr[i], sizeof(uint32_t)*nq);
  while(1){
    rec(i+1, v);
    if(v > Rhi / p) break;
    v*=p;
    for(int j=0;j<nq;j++) rr[i+1][j] = (uint32_t)(((u64)rr[i+1][j]*p) % q[j]);
  }
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: k Rlo Rhi B\n");return 1;}
  k=atoi(argv[1]); Rlo=parse128(argv[2]); Rhi=parse128(argv[3]); int B=atoi(argv[4]);
  {int c=0; for(u64 x=2;c<k;x++){int ip=1; for(u64 d=2;d*d<=x;d++) if(x%d==0){ip=0;break;} if(ip) sp[c++]=x;} }
  P=1; for(int i=0;i<k;i++) P*=sp[i];
  nq=0; for(int x=(int)sp[k-1]+1;x<=B;x++){int ip=1; for(int d=2;d*d<=x;d++) if(x%d==0){ip=0;break;} if(ip) q[nq++]=x;}
  // candidates: d = j*P/q_i, q_i not | j, d <= P/2 ; sorted ascending, unique
  nd=0;
  for(int i=0;i<k;i++){ u64 b=P/sp[i]; for(u64 j=1; j*b<=P/2; j++){ if(j%sp[i]==0) continue; dv[nd]=j*b; dq[nd]=i; nd++; } }
  for(int a=0;a<nd;a++) for(int b=a+1;b<nd;b++) if(dv[b]<dv[a]){ u64 t=dv[a];dv[a]=dv[b];dv[b]=t; int s=dq[a];dq[a]=dq[b];dq[b]=s; }
  for(int a=1;a<nd;a++) if(dv[a]==dv[a-1]){fprintf(stderr,"dup cand\n");return 1;}
  needR=malloc(sizeof(uint32_t)*nd*nq); needL=malloc(sizeof(uint32_t)*nd*nq);
  for(int c=0;c<nd;c++) for(int i=0;i<nq;i++){ uint32_t m=(uint32_t)(dv[c]%q[i]); needR[(size_t)c*nq+i]=(q[i]-m)%q[i]; needL[(size_t)c*nq+i]=m; }
  for(int j=0;j<nq;j++) rr[0][j]=(uint32_t)(P%q[j]);
  fprintf(stderr,"k=%d P=%llu trial primes %d (up to %d) candidates/side %d\n",k,P,nq,B,nd);
  rec(0,(u128)P);
  printf("SUMMARY k=%d Rlo=",k); print128(stdout,Rlo); printf(" Rhi="); print128(stdout,Rhi);
  printf(" B=%d centres=%llu fails=%llu cofactor_tests=%llu cofactor_ok=%llu maxdR=%llu maxdL=%llu hash=%016llx\n",B,ncent,nfail,nco,nco_ok,maxdR,maxdL,hashc);
  return 0;
}
