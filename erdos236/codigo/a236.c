/* a236.c -- Program A for Erdos #236.
   f(n) = #{k>=0 : n-2^k prime}.  Only n = 6t+3 are examined (for n < 2^40,
   f(n) >= 22 forces 3 | n; see write-up).  For n = 6t+3 > 3:
     k = 0      : n-1 even > 2, never prime
     k odd      : n-2^k = 6s+1 with s = t - (2^k-2)/6
     k even>=2  : n-2^k = 6s+5 with s = t - (2^k-4)/6 - 1
   Bitmaps A1[s] = [6s+1 prime], A5[s] = [6s+5 prime] are produced by a
   segmented sieve into a ring buffer of H = 2^31 bits per class, which holds
   every shift with k <= 33.  The shifted bitmaps are added in 6-bit
   bit-sliced counters (c(n) = #{1<=k<=33 : n-2^k prime}).  For k = 34..39
   (needed only for n > 2^34) each candidate with c(n) >= T - F is finished
   with a deterministic Miller-Rabin test; F = number of such far k.
   Every reported n is recomputed from scratch with Miller-Rabin for all k.
   usage: a236 X X1 T1 T2 [HISTMAX [WINDOWS TW]]   WINDOWS = "lo:hi,lo:hi,..."
     reports every n=6t+3 <= X with f(n) >= T1 (n <= X1) or >= T2 (n > X1)
     histogram of f over n=6t+3 <= min(HISTMAX, 2^34) is printed.
     optional windows: also report (as "W n f") every n=6t+3 in a window with f(n) >= TW. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef uint64_t u64; typedef int64_t i64; typedef unsigned __int128 u128;

/* windows: list "lo:hi,lo:hi,..." */
static int NWIN=0; static u64 WL[16], WH[16];
static void parse_win(const char*s){ while(*s && NWIN<16){ char*e; WL[NWIN]=strtoull(s,&e,10); s=e; if(*s==':') s++; WH[NWIN]=strtoull(s,&e,10); s=e; NWIN++; if(*s==',') s++; else break; } }
static int in_win(u64 n){ for(int i=0;i<NWIN;i++) if(n>=WL[i]&&n<=WH[i]) return 1; return 0; }
static int blk_win(u64 lo,u64 hi){ for(int i=0;i<NWIN;i++) if(!(hi<WL[i]||lo>WH[i])) return 1; return 0; }

static u64 mulmod(u64 a, u64 b, u64 m){ return (u64)((u128)a*b % m); }
static u64 powmod(u64 a, u64 e, u64 m){ u64 r=1; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static int isprime_mr(u64 n){
  static const u64 B[12]={2,3,5,7,11,13,17,19,23,29,31,37};
  if(n<2) return 0;
  for(int i=0;i<12;i++){ if(n==B[i]) return 1; if(n%B[i]==0) return 0; }
  u64 d=n-1; int s=0; while(!(d&1)){ d>>=1; s++; }
  for(int i=0;i<12;i++){
    u64 x=powmod(B[i],d,n);
    if(x==1||x==n-1) continue;
    int ok=0; for(int r=1;r<s;r++){ x=mulmod(x,x,n); if(x==n-1){ok=1;break;} }
    if(!ok) return 0;
  }
  return 1;
}
static int f_direct(u64 n){ int c=0; for(int k=0;k<64 && ((u64)1<<k)<n;k++) c+=isprime_mr(n-((u64)1<<k)); return c; }

#define LOGH 31
#define H ((i64)1<<LOGH)          /* bits per class in ring */
#define HW (H>>6)                 /* words per class */
#define LOGB 22
#define BLK ((i64)1<<LOGB)        /* t-values per block */
#define BW (BLK>>6)
#define KB 33                     /* k <= KB from ring */
#define SUB 1024                  /* words per counting sub-block */

int main(int argc,char**argv){
  if(argc<5){ fprintf(stderr,"usage: a236 X X1 T1 T2 [HISTMAX]\n"); return 1; }
  u64 X=strtoull(argv[1],0,10), X1=strtoull(argv[2],0,10);
  int T1=atoi(argv[3]), T2=atoi(argv[4]);
  u64 HISTMAX = argc>5? strtoull(argv[5],0,10) : 0;
  int TW = argc>7? atoi(argv[7]) : 99; if(argc>7) parse_win(argv[6]);
  u64 nwin=0, wcnt[64]; memset(wcnt,0,sizeof wcnt);
  if(X >= ((u64)1<<40)){ fprintf(stderr,"X must be < 2^40\n"); return 1; }
  i64 tmax=(i64)((X-3)/6);                 /* n=6t+3 <= X */
  i64 nblk=(tmax+BLK)/BLK;
  i64 smax=nblk*BLK;                       /* sieve s < smax */
  u64 lim=(u64)sqrt((double)(6*(u64)smax+6))+2;
  /* small primes */
  char *sp=calloc(lim+1,1); u64 np=0;
  for(u64 i=2;i<=lim;i++) if(!sp[i]){ for(u64 j=i*i;j<=lim;j+=i) sp[j]=1; }
  for(u64 i=5;i<=lim;i++) if(!sp[i]) np++;
  u64 *P=malloc(np*8); i64 *nx1=malloc(np*8), *nx5=malloc(np*8); np=0;
  for(u64 i=5;i<=lim;i++) if(!sp[i]){
    u64 q=i; P[np]=q;
    u64 inv6=0; for(u64 a=1;a<q;a++) if((6*a)%q==1){inv6=a;break;}
    /* class c: 6s+c == 0 mod q  <=> s == -c*inv6 mod q ; start at 6s+c >= q*q */
    for(int cc=0;cc<2;cc++){
      u64 c= cc?5:1; u64 r=(q - (c*inv6)%q)%q;
      u64 s0=(q*q - c + 5)/6;               /* ceil((q^2-c)/6) */
      u64 s=s0 + ((r + q - s0%q)%q);
      if(cc) nx5[np]=(i64)s; else nx1[np]=(i64)s;
    }
    np++;
  }
  free(sp);
  u64 *R1=calloc(HW,8), *R5=calloc(HW,8);
  if(!R1||!R5){ fprintf(stderr,"alloc\n"); return 1; }
  /* shifts */
  i64 J[KB+1]; int CL[KB+1];
  for(int k=1;k<=KB;k++){ u64 p=(u64)1<<k; if(k&1){ J[k]=(i64)((p-2)/6); CL[k]=1; } else { J[k]=(i64)((p-4)/6)+1; CL[k]=5; } }
  u64 C[6][SUB];
  u64 hist[64]; memset(hist,0,sizeof hist);
  u64 histlim = HISTMAX < ((u64)1<<34) ? HISTMAX : ((u64)1<<34);
  u64 ncand=0, nrep=0, nmismatch=0, pc1=0, pc5=0;
  u64 cntv[64]; memset(cntv,0,sizeof cntv); u64 first[64]; memset(first,0,sizeof first);
  u64 cntv1[64]; memset(cntv1,0,sizeof cntv1);
  u64 ckpt[3]={10000000000ULL,100000000000ULL,1000000000000ULL}; int ck=0;
  clock_t t_start=clock();
  FILE *out=stdout;
  for(i64 b=0;b<nblk;b++){
    i64 t0=b*BLK;
    /* ---- sieve s in [t0,t0+BLK) into ring ---- */
    i64 w0=(t0>>6)&(HW-1);
    u64 *S1=R1+w0, *S5=R5+w0;
    memset(S1,0xff,BW*8); memset(S5,0xff,BW*8);
    if(t0==0){ S1[0]&=~1ULL; } /* s=0 class1 is 1: not prime */
    uint8_t *B1=(uint8_t*)S1, *B5=(uint8_t*)S5;
    i64 end=t0+BLK;
    for(u64 i=0;i<np;i++){
      i64 q=(i64)P[i];
      i64 s=nx1[i];
      if(s<end){ for(;s<end;s+=q){ i64 o=s-t0; B1[o>>3]&=(uint8_t)~(1u<<(o&7)); } nx1[i]=s; }
      s=nx5[i];
      if(s<end){ for(;s<end;s+=q){ i64 o=s-t0; B5[o>>3]&=(uint8_t)~(1u<<(o&7)); } nx5[i]=s; }
    }
    /* prime counting for checkpoints: count primes 6s+1, 6s+5 <= ckpt within block */

    {
      for(i64 w=0;w<BW;w++){
        i64 sb=t0+64*w; /* s values sb..sb+63 */
        u64 m1=S1[w], m5=S5[w];
        /* restrict to 6s+1 <= X and 6s+5 <= X for the total count */
        u64 lo=6*(u64)sb;
        if(lo+6*63+5 <= X){ pc1+=__builtin_popcountll(m1); pc5+=__builtin_popcountll(m5); }
        else for(int i=0;i<64;i++){ u64 v=lo+6*(u64)i; if(v+1<=X && (m1>>i&1)) pc1++; if(v+5<=X && (m5>>i&1)) pc5++; }
      }
    }
    /* ---- count for t in [t0,t0+BLK) ---- */
    u64 nmaxblk=6*(u64)(t0+BLK-1)+3;
    int F=0; for(int k=KB+1;k<40;k++) if(((u64)1<<k) < nmaxblk) F++;
    u64 nminblk=6*(u64)t0+3;
    int Tb = (nminblk<=X1)? T1 : T2;
    int inwin = blk_win(nminblk,nmaxblk);
    if(inwin && TW < Tb) Tb = TW;
    int thr = Tb - F; if(thr<1) thr=1;
    int dohist = (nminblk <= histlim);
    for(i64 sw=0;sw<BW;sw+=SUB){
      for(int i=0;i<6;i++) memset(C[i],0,sizeof(u64)*SUB);
      for(int k=1;k<=KB;k++){
        u64 *R = CL[k]==1? R1:R5;
        i64 pos0=t0+64*sw-J[k];
        int r=(int)(pos0&63);
        i64 q0=(pos0>>6)&(HW-1);
        u64 c0,c1,c2,c3,c4,c5,x,cy,tt;
        if(q0+SUB+1<=HW){
          u64 *src=R+q0;
          if(r==0){ for(int w=0;w<SUB;w++){ x=src[w];
              cy=x; tt=C[0][w]&cy; C[0][w]^=cy; cy=tt; tt=C[1][w]&cy; C[1][w]^=cy; cy=tt; tt=C[2][w]&cy; C[2][w]^=cy; cy=tt;
              tt=C[3][w]&cy; C[3][w]^=cy; cy=tt; tt=C[4][w]&cy; C[4][w]^=cy; cy=tt; C[5][w]^=cy; } }
          else { for(int w=0;w<SUB;w++){ x=(src[w]>>r)|(src[w+1]<<(64-r));
              cy=x; tt=C[0][w]&cy; C[0][w]^=cy; cy=tt; tt=C[1][w]&cy; C[1][w]^=cy; cy=tt; tt=C[2][w]&cy; C[2][w]^=cy; cy=tt;
              tt=C[3][w]&cy; C[3][w]^=cy; cy=tt; tt=C[4][w]&cy; C[4][w]^=cy; cy=tt; C[5][w]^=cy; } }
        } else {
          for(int w=0;w<SUB;w++){ u64 lo=R[(q0+w)&(HW-1)], hi=R[(q0+w+1)&(HW-1)];
            x= r? (lo>>r)|(hi<<(64-r)) : lo;
            cy=x; tt=C[0][w]&cy; C[0][w]^=cy; cy=tt; tt=C[1][w]&cy; C[1][w]^=cy; cy=tt; tt=C[2][w]&cy; C[2][w]^=cy; cy=tt;
            tt=C[3][w]&cy; C[3][w]^=cy; cy=tt; tt=C[4][w]&cy; C[4][w]^=cy; cy=tt; C[5][w]^=cy; }
        }
        (void)c0;(void)c1;(void)c2;(void)c3;(void)c4;(void)c5;
      }
      /* histogram (only where f = c exactly, i.e. n < 2^34, and n <= histlim) */
      if(dohist){
        for(int w=0;w<SUB;w++){
          for(int i=0;i<64;i++){ i64 t=t0+64*(sw+w)+i; u64 n=6*(u64)t+3; if(n>X || n>histlim) break;
            int v=(int)((C[0][w]>>i&1)|((C[1][w]>>i&1)<<1)|((C[2][w]>>i&1)<<2)|((C[3][w]>>i&1)<<3)|((C[4][w]>>i&1)<<4)|((C[5][w]>>i&1)<<5));
            if(n>3) hist[v]++; }
        }
      }
      /* candidates: c >= thr */
      for(int w=0;w<SUB;w++){
        u64 ge=0, eq=~0ULL;
        for(int bi=5;bi>=0;bi--){ u64 cb=C[bi][w]; if((thr>>bi)&1){ eq&=cb; } else { ge|=eq&cb; eq&=~cb; } }
        ge|=eq;
        while(ge){
          int i=__builtin_ctzll(ge); ge&=ge-1;
          i64 t=t0+64*(sw+w)+i; u64 n=6*(u64)t+3;
          if(n>X || n<=3) continue;
          ncand++;
          int c=(int)((C[0][w]>>i&1)|((C[1][w]>>i&1)<<1)|((C[2][w]>>i&1)<<2)|((C[3][w]>>i&1)<<3)|((C[4][w]>>i&1)<<4)|((C[5][w]>>i&1)<<5));
          int Fn=0; for(int k=KB+1;k<40;k++) if(((u64)1<<k)<n) Fn++;
          int inw_n = in_win(n);
          if(!inw_n && c+Fn < ((n<=X1)?T1:T2)) continue;   /* cannot reach the threshold */
          int fa=0; for(int k=KB+1;k<40;k++){ u64 p=(u64)1<<k; if(p<n) fa+=isprime_mr(n-p); }
          int f=c+fa;
          int Tn = (n<=X1)? T1:T2;
          if(in_win(n) && f>=TW){ int fd=f_direct(n); if(fd!=f){ nmismatch++; fprintf(out,"MISMATCH n=%llu sieve=%d direct=%d\n",(unsigned long long)n,f,fd);} fprintf(out,"W %llu %d\n",(unsigned long long)n,f); nwin++; wcnt[f]++; }
          if(f>=Tn){
            int fd=f_direct(n);
            if(fd!=f){ nmismatch++; fprintf(out,"MISMATCH n=%llu sieve=%d direct=%d\n",(unsigned long long)n,f,fd); }
            fprintf(out,"N %llu %d\n",(unsigned long long)n,f); nrep++;
            if(n<=X1){ cntv1[f]++; }
            cntv[f]++; if(!first[f]||n<first[f]) first[f]=n;
          }
        }
      }
    }
    /* checkpoints for prime counts */
    while(ck<3 && ckpt[ck]<=X && 6*(u64)(t0+BLK)+1 > ckpt[ck]) { ck++; }
    if((b & 1023)==0){ fprintf(stderr,"blk %lld/%lld t0=%lld cand=%llu rep=%llu %.1fs\n",(long long)b,(long long)nblk,(long long)t0,(unsigned long long)ncand,(unsigned long long)nrep,(double)(clock()-t_start)/CLOCKS_PER_SEC); }
  }
  u64 pi = pc1+pc5 + (X>=2) + (X>=3);
  fprintf(out,"PI %llu %llu\n",(unsigned long long)X,(unsigned long long)pi);
  if(NWIN){ fprintf(out,"WINDOWS %d TW=%d reported=%llu\n",NWIN,TW,(unsigned long long)nwin); for(int v=0;v<64;v++) if(wcnt[v]) fprintf(out,"WCOUNT f=%d %llu\n",v,(unsigned long long)wcnt[v]); }
  fprintf(out,"CAND %llu REPORTED %llu MISMATCH %llu\n",(unsigned long long)ncand,(unsigned long long)nrep,(unsigned long long)nmismatch);
  for(int v=0;v<64;v++) if(cntv[v]) fprintf(out,"COUNT f=%d all=%llu le_X1=%llu first=%llu\n",v,(unsigned long long)cntv[v],(unsigned long long)cntv1[v],(unsigned long long)first[v]);
  if(histlim) for(int v=0;v<64;v++) if(hist[v]) fprintf(out,"HIST %llu f=%d %llu\n",(unsigned long long)histlim,v,(unsigned long long)hist[v]);
  fprintf(out,"TIME %.1f\n",(double)(clock()-t_start)/CLOCKS_PER_SEC);
  return 0;
}
