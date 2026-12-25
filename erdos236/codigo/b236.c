/* b236.c -- Program B for Erdos #236 (written separately from a236.c).
   All odd n (no mod-3 restriction).  Odd-index layout: bit i <-> 2i+1.
   For odd n = 2i+1 and k >= 1: n - 2^k = 2(i - 2^(k-1)) + 1.
   Byte-array segmented sieve (pre-sieved pattern for 3,5,7,11,13), packed to
   bits by a multiply trick into a ring of 2^32 bits (all shifts k <= 32).
   The 32 shifted words are summed by a Harley-Seal carry-save network.
   k = 33..39 by Miller-Rabin (Montgomery arithmetic, 7 Sinclair bases).
   usage: b236 X X1 T1 T2 [WINDOWS TW] : print every odd n <= X with f(n) >= T1 (n<=X1),
   f(n) >= T2 (n > X1); optionally also "W n f" for odd n in the windows "lo:hi,lo:hi" with f(n) >= TW. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
typedef uint64_t u64; typedef int64_t i64; typedef unsigned __int128 u128;

/* windows: list "lo:hi,lo:hi,..." */
static int NWIN=0; static u64 WL[16], WH[16];
static void parse_win(const char*s){ while(*s && NWIN<16){ char*e; WL[NWIN]=strtoull(s,&e,10); s=e; if(*s==':') s++; WH[NWIN]=strtoull(s,&e,10); s=e; NWIN++; if(*s==',') s++; else break; } }
static int in_win(u64 n){ for(int i=0;i<NWIN;i++) if(n>=WL[i]&&n<=WH[i]) return 1; return 0; }
static int blk_win(u64 lo,u64 hi){ for(int i=0;i<NWIN;i++) if(!(hi<WL[i]||lo>WH[i])) return 1; return 0; }

/* ---- Montgomery Miller-Rabin ---- */
static u64 mont_inv(u64 n){ u64 x=n; for(int i=0;i<6;i++) x*=2-n*x; return x; } /* n*x == 1 mod 2^64 */
static u64 mredc(u128 T, u64 n, u64 ninv){ u64 m=(u64)T*(-ninv); u128 t=(T+(u128)m*n)>>64; u64 r=(u64)t; /* may overflow if n>2^63; n<2^40 here */ return r>=n? r-n : r; }
static int mr_mont(u64 n){
  static const u64 W[7]={2,325,9375,28178,450775,9780504,1795265022};
  if(n<2) return 0; if(n%2==0) return n==2; if(n%3==0) return n==3; if(n<25) return 1;
  u64 ninv=mont_inv(n);
  u64 r1=(u64)(((u128)1<<64)%n);           /* R mod n */
  u64 r2=(u64)(((u128)r1*r1)%n);            /* R^2 mod n */
  u64 d=n-1; int s=0; while(!(d&1)){ d>>=1; s++; }
  u64 one=r1, mone=n-r1;
  for(int i=0;i<7;i++){
    u64 a=W[i]%n; if(a==0) continue;
    u64 am=mredc((u128)a*r2,n,ninv), x=one; u64 e=d, b=am;
    while(e){ if(e&1) x=mredc((u128)x*b,n,ninv); b=mredc((u128)b*b,n,ninv); e>>=1; }
    if(x==one||x==mone) continue;
    int ok=0; for(int j=1;j<s;j++){ x=mredc((u128)x*x,n,ninv); if(x==mone){ok=1;break;} if(x==one) break; }
    if(!ok) return 0;
  }
  return 1;
}
static int f_slow(u64 n){ int c=0; for(u64 p=1;p<n;p<<=1) c+=mr_mont(n-p); return c; }

#define LOGR 32
#define RB ((i64)1<<LOGR)     /* ring bits (odd indices) */
#define RW (RB>>6)
#define SEG ((i64)1<<23)      /* odd indices per segment */
#define SW (SEG>>6)
#define KR 32                 /* k <= 32 from ring */
#define PAT (3*5*7*11*13)

int main(int argc,char**argv){
  if(argc<5){ fprintf(stderr,"usage: b236 X X1 T1 T2\n"); return 1; }
  u64 X=strtoull(argv[1],0,10), X1=strtoull(argv[2],0,10); int T1=atoi(argv[3]), T2=atoi(argv[4]);
  if(X >= ((u64)1<<40)){ fprintf(stderr,"X<2^40 required\n"); return 1; }
  int TW = argc>6? atoi(argv[6]) : 99; if(argc>6) parse_win(argv[5]);
  u64 nwin=0, wcnt[64]={0};
  i64 imax=(i64)((X-1)/2);                  /* odd n=2i+1 <= X */
  i64 nseg=(imax+SEG)/SEG;
  u64 top=2*(u64)(nseg*SEG)+1;
  u64 lim=2; while(lim*lim<=top) lim++;
  /* odd primes up to lim, by trial division of candidates (simple, independent) */
  u64 cap=lim/2+16; u64 *Q=malloc(cap*8); u64 nq=0;
  for(u64 m=3;m<=lim;m+=2){ int pr=1; for(u64 j=0;j<nq && Q[j]*Q[j]<=m;j++) if(m%Q[j]==0){pr=0;break;} if(pr) Q[nq++]=m; }
  i64 *nxt=malloc(nq*8);
  for(u64 j=0;j<nq;j++){ u64 q=Q[j]; nxt[j]=(i64)((q*q-1)/2); } /* index of q^2; step q */
  /* pattern for 3..13: byte = 1 unless 2i+1 divisible by 3,5,7,11,13 */
  uint8_t *pat=malloc(PAT+SEG); 
  for(i64 i=0;i<PAT;i++){ u64 m=2*(u64)i+1; pat[i]=(m%3&&m%5&&m%7&&m%11&&m%13); }
  int jstart=0; while(jstart<(int)nq && Q[jstart]<=13) jstart++;
  uint8_t *sg=malloc(SEG+64);
  u64 *ring=calloc(RW,8); if(!ring){ fprintf(stderr,"alloc\n"); return 1; }
  u64 pcount=0, ncand=0, nrep=0, nmis=0;
  u64 cnt[64]={0}, cnt1[64]={0}, first[64]={0}, cnt3[64]={0};
  clock_t t0c=clock();
  for(i64 sgi=0;sgi<nseg;sgi++){
    i64 i0=sgi*SEG, i1=i0+SEG;
    /* fill from pattern */
    i64 off=i0%PAT; i64 done=0;
    while(done<SEG){ i64 len=PAT-off; if(len>SEG-done) len=SEG-done; memcpy(sg+done,pat+off,len); done+=len; off=0; }
    if(i0==0){ sg[0]=0; sg[1]=1; sg[2]=1; sg[3]=1; sg[5]=1; sg[6]=1; } /* 1 no; 3,5,7,11,13 yes */
    for(u64 j=jstart;j<nq;j++){
      i64 q=(i64)Q[j], i=nxt[j];
      if(i>=i1) continue;
      for(;i<i1;i+=q) sg[i-i0]=0;
      nxt[j]=i;
    }
    /* pack into ring */
    u64 *dst=ring+((i0>>6)&(RW-1));
    for(i64 w=0;w<SW;w++){
      u64 word=0; const uint8_t *p=sg+64*w;
      for(int b=0;b<8;b++){ u64 v; memcpy(&v,p+8*b,8); word|=((v*0x0102040810204080ULL)>>56)<<(8*b); }
      dst[w]=word;
    }
    /* prime count (odd primes 2i+1 <= X) */
    for(i64 w=0;w<SW;w++){ i64 ib=i0+64*w; u64 word=dst[w];
      if(2*(u64)(ib+63)+1<=X) pcount+=__builtin_popcountll(word);
      else for(int b=0;b<64;b++) if((word>>b&1) && 2*(u64)(ib+b)+1<=X) pcount++; }
    /* counting for odd n with index in [i0,i1) */
    u64 nhi=2*(u64)(i1-1)+1, nlo=2*(u64)i0+1;
    int F=0; for(int k=KR+1;k<=39;k++) if(((u64)1<<k)<nhi) F++;
    int Tb=(nlo<=X1)?T1:T2;
    if(blk_win(nlo,nhi) && TW<Tb) Tb=TW;
    int thr=Tb-F; if(thr<1) thr=1;
    u64 addc=(u64)(64-thr);
    for(i64 w=0;w<SW;w++){
      i64 ib=i0+64*w;
      u64 x[KR];
      for(int k=1;k<=KR;k++){
        i64 pos=ib-((i64)1<<(k-1));
        int r=(int)(pos&63); u64 qw=(u64)((pos>>6)&(RW-1));
        u64 lo=ring[qw];
        x[k-1]= r? (lo>>r)|(ring[(qw+1)&(RW-1)]<<(64-r)) : lo;
      }
      u64 ones=0,twos=0,fours=0,eights=0,sixteens=0,thirtytwos=0,twosA,twosB,foursA,foursB,eightsA,eightsB,sx,u;
#define CSA(h,l,a,b,c) { u=(a)^(b); h=((a)&(b))|(u&(c)); l=u^(c); }
      for(int g=0;g<KR;g+=16){
        CSA(twosA,ones,ones,x[g+0],x[g+1]); CSA(twosB,ones,ones,x[g+2],x[g+3]); CSA(foursA,twos,twos,twosA,twosB);
        CSA(twosA,ones,ones,x[g+4],x[g+5]); CSA(twosB,ones,ones,x[g+6],x[g+7]); CSA(foursB,twos,twos,twosA,twosB);
        CSA(eightsA,fours,fours,foursA,foursB);
        CSA(twosA,ones,ones,x[g+8],x[g+9]); CSA(twosB,ones,ones,x[g+10],x[g+11]); CSA(foursA,twos,twos,twosA,twosB);
        CSA(twosA,ones,ones,x[g+12],x[g+13]); CSA(twosB,ones,ones,x[g+14],x[g+15]); CSA(foursB,twos,twos,twosA,twosB);
        CSA(eightsB,fours,fours,foursA,foursB);
        CSA(sx,eights,eights,eightsA,eightsB);
        { u64 t=sixteens&sx; sixteens^=sx; thirtytwos^=t; }
      }
      u64 pl[6]={ones,twos,fours,eights,sixteens,thirtytwos};
      u64 cy=0; for(int j=0;j<6;j++){ u64 a=pl[j]; if((addc>>j)&1) cy=a|cy; else cy=a&cy; }
      while(cy){
        int b=__builtin_ctzll(cy); cy&=cy-1;
        u64 n=2*(u64)(ib+b)+1; if(n>X || n<=3) continue;
        ncand++;
        int c=0; for(int j=0;j<6;j++) c|=(int)((pl[j]>>b)&1)<<j;
        int Tn=(n<=X1)?T1:T2;
        int inw=in_win(n);
        int Te = (inw && TW<Tn)? TW : Tn;
        int fr=0, rem=0; for(int k=KR+1;k<=39;k++) if(((u64)1<<k)<n) rem++;
        for(int k=KR+1;k<=39 && c+fr+rem>=Te;k++){ u64 p=(u64)1<<k; if(p>=n) break; rem--; fr+=mr_mont(n-p); }
        int f=c+fr;
        if(inw && f>=TW){ int fs=f_slow(n); if(fs!=f){ nmis++; printf("MISMATCH %llu %d %d\n",(unsigned long long)n,f,fs);} printf("W %llu %d\n",(unsigned long long)n,f); nwin++; wcnt[f]++; }
        if(f>=Tn){
          int fs=f_slow(n); if(fs!=f){ nmis++; printf("MISMATCH %llu %d %d\n",(unsigned long long)n,f,fs); }
          printf("N %llu %d %d\n",(unsigned long long)n,f,(int)(n%3)); nrep++;
          cnt[f]++; if(n<=X1) cnt1[f]++; if(n%3) cnt3[f]++; if(!first[f]||n<first[f]) first[f]=n;
        }
      }
    }
    if((sgi&255)==0) fprintf(stderr,"seg %lld/%lld cand=%llu rep=%llu %.1fs\n",(long long)sgi,(long long)nseg,(unsigned long long)ncand,(unsigned long long)nrep,(double)(clock()-t0c)/CLOCKS_PER_SEC);
  }
  printf("PI %llu %llu\n",(unsigned long long)X,(unsigned long long)(pcount+(X>=2)));
  if(NWIN){ printf("WINDOWS %d TW=%d reported=%llu\n",NWIN,TW,(unsigned long long)nwin); for(int v=0;v<64;v++) if(wcnt[v]) printf("WCOUNT f=%d %llu\n",v,(unsigned long long)wcnt[v]); }
  printf("CAND %llu REPORTED %llu MISMATCH %llu\n",(unsigned long long)ncand,(unsigned long long)nrep,(unsigned long long)nmis);
  for(int v=0;v<64;v++) if(cnt[v]) printf("COUNT f=%d all=%llu le_X1=%llu not_div3=%llu first=%llu\n",v,(unsigned long long)cnt[v],(unsigned long long)cnt1[v],(unsigned long long)cnt3[v],(unsigned long long)first[v]);
  printf("TIME %.1f\n",(double)(clock()-t0c)/CLOCKS_PER_SEC);
  return 0;
}
