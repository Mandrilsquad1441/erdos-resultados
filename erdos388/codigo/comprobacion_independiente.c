// m388b.c -- coordinator's independent sieve for Erdos #388, fast version (same tests as m388.c).
// x passes iff for every prime q <= QMAX, P_k1(x) mod q lies in {P_k2(s) mod q}. Necessary for
// P_k1(x) = P_k2(y); survivors are checked exactly afterwards in Python.
// Wheel: CRT over the smallest informative primes, modulus M <= X/32 (<= 2^50). For a residue r mod M,
// x = r + M t, and for a later prime q:  x = M (c + t) mod q with c = r M^{-1} mod q, so the allowed t
// form a fixed periodic bit pattern PT_q shifted by c. c is carried through the CRT recursion by table
// lookups (no division per leaf). 64 values of t per word; NV patterns ANDed; tail primes by remainder.
// Usage: m388b k1 k2 X part nparts outfile
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
#define QMAX 4000
#define NV 20
static int k1,k2; static u64 X;
static int nq; static int Q[700]; static unsigned char *Aok[700]; static int cntA[700];
static int nw; static u64 M=1; static int nvec; static int vq[NV]; static u64 *PT[NV];
static int ntail; static int tq[700]; static unsigned char *ta[700];
static long part, nparts; static long leafidx=0; static u64 leaves=0, bitsTested=0, surv=0; static FILE*out;
static u64 tmaxAll; static int nwords;
// per wheel level i and vec prime j: step[i][j][d] = (m_i * d * Minv_j) mod q_j, m_i = product of wheel primes before i
static unsigned *step[64][NV];
static u64 inv(u64 a,u64 m){ long long t=0,nt=1; long long r=(long long)m, nr=(long long)(a%m);
  while(nr){ long long qq=r/nr, tmp=t-qq*nt; t=nt; nt=tmp; tmp=r-qq*nr; r=nr; nr=tmp; }
  if(t<0) t+=(long long)m; return (u64)t; }
static inline u64 ext64(const u64*W, u64 o){ u64 q=o>>6, s=o&63; return s? (W[q]>>s)|(W[q+1]<<(64-s)) : W[q]; }
static int PD; static long nodeidx=0;   // work is split between parts at wheel depth PD
static void leaf(u64 r, const unsigned *c){
  if(PD==nw && (leafidx++)%nparts!=part) return;
  leaves++;
  if(r> X) return;
  u64 tmax = (X - r)/M;               // t in [t0, tmax]
  u64 t0 = (r==0)?1:0;
  for(u64 w=0; 64*w<=tmax; w++){
    u64 mask=~0ull;
    if(64*w+63>tmax) mask = (tmax-64*w==63)?~0ull: ((1ull<<(tmax-64*w+1))-1);
    if(w==0 && t0) mask&=~1ull;
    for(int j=0;j<nvec && mask;j++) mask &= ext64(PT[j], (u64)c[j] + 64*w);
    while(mask){
      int b=__builtin_ctzll(mask); mask&=mask-1;
      u64 x=r+M*(64*w+b); bitsTested++;
      int ok=1;
      for(int j=0;j<ntail;j++) if(!ta[j][x%(u64)tq[j]]){ok=0;break;}
      if(ok){ surv++; fprintf(out,"%d %d %llu\n",k1,k2,(unsigned long long)x); }
    }
  }
}
static void rec(int i, u64 r, u64 m, const unsigned *c){
  if(i==PD && PD<nw){ if((nodeidx++)%nparts!=part) return; }
  if(i==nw){ leaf(r,c); return; }
  u64 q=(u64)Q[i]; u64 im=inv(m%q,q);
  unsigned c2[NV];
  for(u64 a=0;a<q;a++) if(Aok[i][a]){
    u64 d=((a + q - r%q) % q) * im % q;        // r + m d == a (mod q)
    for(int j=0;j<nvec;j++){ unsigned v=c[j]+step[i][j][d]; c2[j]= v>=(unsigned)vq[j]? v-(unsigned)vq[j] : v; }
    rec(i+1, r + m*d, m*q, c2);
  }
}
int main(int argc,char**argv){
  if(argc<7){fprintf(stderr,"usage: m388b k1 k2 X part nparts outfile\n");return 1;}
  k1=atoi(argv[1]); k2=atoi(argv[2]); X=strtoull(argv[3],0,10); part=atol(argv[4]); nparts=atol(argv[5]);
  out=fopen(argv[6],"a"); if(!out){perror("out");return 1;}
  for(int q=2;q<=QMAX;q++){ int pr=1; for(int d=2;d*d<=q;d++) if(q%d==0){pr=0;break;} if(!pr) continue;
    unsigned char *V=calloc(q,1);
    for(int s=0;s<q;s++){ u64 p=1; for(int i=0;i<k2;i++) p=p*(u64)((s+i)%q)%q; V[p]=1; }
    unsigned char *A=calloc(q,1); int cc=0;
    for(int s=0;s<q;s++){ u64 p=1; for(int i=0;i<k1;i++) p=p*(u64)((s+i)%q)%q; A[s]=V[p]; cc+=A[s]; }
    free(V);
    if(cc<q){ Q[nq]=q; Aok[nq]=A; cntA[nq]=cc; nq++; } else free(A);
  }
  u64 Mmax = X/32; if(Mmax> (1ull<<50)) Mmax=1ull<<50;
  while(nw<nq && (u128)M*Q[nw] <= Mmax){ M*=Q[nw]; nw++; }
  tmaxAll = X/M + 1; nwords = (int)(tmaxAll/64 + 2);
  for(int i=nw;i<nq && nvec<NV;i++){
    int q=Q[i]; vq[nvec]=q; u64 Mq=M%(u64)q;
    // PT bit s (s = c + t, any s >= 0): allowed iff A[(M s) mod q]
    u64 nbits = (u64)q + 64ull*(nwords+2);
    u64 *W=calloc(nbits/64+2,8);
    for(u64 s=0;s<nbits;s++){ if(Aok[i][(Mq*(s%q))%q]) W[s>>6]|=1ull<<(s&63); }
    PT[nvec]=W; nvec++;
  }
  for(int i=nw+nvec;i<nq;i++){ tq[ntail]=Q[i]; ta[ntail]=Aok[i]; ntail++; }
  // step tables: c_j(r) = r * Minv_j mod q_j; r = sum m_i d_i  =>  c_j += m_i d_i Minv_j
  { u64 m=1; for(int i=0;i<nw;i++){ int q=Q[i];
      for(int j=0;j<nvec;j++){ u64 qj=(u64)vq[j]; u64 Minv=inv(M%qj,qj); step[i][j]=malloc(sizeof(unsigned)*q);
        for(int d=0;d<q;d++) step[i][j][d]=(unsigned)((u128)(m%qj)*(u64)d%qj*Minv%qj); }
      m*=(u64)q; } }
  double dens=1; for(int i=0;i<nw;i++) dens*= (double)cntA[i]/Q[i];
  fprintf(stderr,"k1=%d k2=%d X=%llu informative<=%d: %d; wheel %d primes M=%llu (leaves ~%.3g, t<=%llu), vec %d, tail %d\n",
    k1,k2,(unsigned long long)X,QMAX,nq,nw,(unsigned long long)M,dens*(double)M,(unsigned long long)tmaxAll,nvec,ntail);
  PD = nw<3? nw : 3;
  unsigned c0[NV]={0};
  rec(0,0,1,c0);
  fclose(out);
  printf("k1=%d k2=%d X=%llu part %ld/%ld: leaves %llu bits_to_tail %llu survivors %llu\n",k1,k2,(unsigned long long)X,part,nparts,
    (unsigned long long)leaves,(unsigned long long)bitsTested,(unsigned long long)surv);
  return 0;
}
