// inc693.c -- Erdos #693: exact maximal gaps a_k(n) for all n in [2,NMAX] by an incremental sieve.
// B_{n,k} = { m in [n, n^k] : m has a divisor d with n < d < 2n };  a_k(n) = max difference of consecutive
// elements, s_k(n) = smaller element of the first pair attaining it.
// Idea: C_n = { m >= 1 : m has a divisor in (n,2n) }.  Going from n to n+1 the divisor window loses d=n+1 and
// gains d=2n, 2n+1.  We keep, for a block of S consecutive integers, the count of window divisors of each m,
// a bitmap (count>0) and a histogram of the distances between consecutive members inside the block.
// Blocks are processed one after another; for each block n runs from the first n with n^k >= block start to NMAX.
// usage: inc693 K NMAX [LOGS=22]      output lines: n a s
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64; typedef int64_t i64;
static u64 S, NW; static uint16_t *cnt; static u64 *bm; static uint32_t *hist; static u64 HCAP;
static i64 first_, last_; static u64 curmax, maxpos; static int valid, tracking;
static void die(const char *s){ fprintf(stderr,"FATAL: %s\n",s); exit(2); }
static inline i64 prev_one(u64 p){ u64 wi=p>>6; u64 w=bm[wi] & ((1ULL<<(p&63))-1);
  while(!w){ if(!wi) return -1; w=bm[--wi]; } return (i64)(wi*64+63-__builtin_clzll(w)); }
static inline i64 next_one(u64 p){ u64 wi=p>>6; u64 w=bm[wi] & ~((2ULL<<(p&63))-1);
  while(!w){ if(++wi>=NW) return -1; w=bm[wi]; } return (i64)(wi*64+__builtin_ctzll(w)); }
static inline void create(u64 q,u64 len){ if(len>=HCAP) die("hist cap"); hist[len]++;
  if(len>curmax){ curmax=len; maxpos=q; valid=1; } else if(len==curmax && valid && q<maxpos) maxpos=q; }
static inline void destroy(u64 q,u64 len){ if(!hist[len]) die("hist underflow"); hist[len]--;
  if(len==curmax && valid && q==maxpos) valid=0; }
static inline void inc(u64 p){ if(cnt[p]==65534) die("count overflow"); if(cnt[p]++) return;
  if(tracking){ i64 q=prev_one(p), r=next_one(p);
    if(q>=0 && r>=0){ destroy(q,r-q); create(q,p-q); create(p,r-p); }
    else if(q>=0){ create(q,p-q); last_=p; }
    else if(r>=0){ create(p,r-p); first_=p; }
    else { first_=last_=p; } }
  bm[p>>6] |= 1ULL<<(p&63); }
static inline void dec(u64 p){ if(!cnt[p]) die("count underflow"); if(--cnt[p]) return;
  bm[p>>6] &= ~(1ULL<<(p&63));
  if(tracking){ i64 q=prev_one(p), r=next_one(p);
    if(q>=0 && r>=0){ destroy(q,p-q); destroy(p,r-p); create(q,r-q); }
    else if(q>=0){ destroy(q,p-q); last_=q; }
    else if(r>=0){ destroy(p,r-p); first_=r; }
    else { first_=last_=-1; } } }
// first gap (difference of consecutive members) >= G among positions [0,P); returns 1 and (*q,*g)
static int scan(u64 P,u64 G,u64 *qq,u64 *gg){ u64 Z=G-1; u64 nw=(P+63)>>6; int seen=0; u64 run=0; i64 lastone=-1;
  for(u64 wi=0; wi<nw; wi++){ u64 w=bm[wi]; if(wi==nw-1 && (P&63)) w&=(1ULL<<(P&63))-1;
    if(!w){ run+=64; continue; }
    int tz=__builtin_ctzll(w), lz=__builtin_clzll(w);
    if(seen && run+tz>=Z){ *qq=lastone; *gg=wi*64+tz-lastone; return 1; }
    if(w&(w-1)){ int hit=0;
      if(Z==0) hit=1; else if(Z<=62){ int hi=63-lz; u64 x=~w & ((1ULL<<hi)-1) & ~((1ULL<<tz)-1); u64 s=1;
        while(2*s<=Z){ x&=x>>s; s*=2; } if(Z>s) x&=x>>(Z-s); hit=(x!=0); }
      if(hit){ u64 t=w; int a=__builtin_ctzll(t); t&=t-1; while(t){ int b=__builtin_ctzll(t); if((u64)(b-a)>=G){ *qq=wi*64+a; *gg=b-a; return 1; } a=b; t&=t-1; } die("scan inner"); } }
    seen=1; lastone=wi*64+63-lz; run=lz; }
  return 0; }
static i64 first_one(u64 P){ u64 nw=(P+63)>>6; for(u64 wi=0; wi<nw; wi++){ u64 w=bm[wi]; if(wi==nw-1 && (P&63)) w&=(1ULL<<(P&63))-1; if(w) return wi*64+__builtin_ctzll(w);} return -1; }
static u64 ipow(u64 n,int k){ u64 r=1; for(int i=0;i<k;i++){ if(r>UINT64_MAX/n) die("pow overflow"); r*=n; } return r; }
int main(int argc,char**argv){ if(argc<3){ fprintf(stderr,"usage: inc693 K NMAX [LOGS]\n"); return 1; }
  int K=atoi(argv[1]); u64 NMAX=strtoull(argv[2],0,10); int LOGS=argc>3?atoi(argv[3]):22; S=1ULL<<LOGS; NW=S>>6; HCAP=S+1;
  cnt=malloc(2*S); bm=malloc(NW*8); hist=calloc(HCAP,4);
  u64 *best=calloc(NMAX+2,8); i64 *pos=malloc((NMAX+2)*8); u64 *prevLast=calloc(NMAX+2,8), *curLast=calloc(NMAX+2,8);
  for(u64 i=0;i<NMAX+2;i++) pos[i]=-1;
  u64 TOP=ipow(NMAX,K); u64 nb=TOP/S+1; u64 n0=2; u64 nscan=0;
  for(u64 b=0; b<nb; b++){ u64 M0=b*S, M1=M0+S-1;
    while(ipow(n0,K)<M0) n0++;
    if(n0>NMAX) break;
    memset(cnt,0,2*S); memset(bm,0,NW*8); tracking=0;
    for(u64 d=n0+1; d<=2*n0-1; d++){ u64 m=(M0+d-1)/d*d; if(m<d) m=d; for(; m<=M1; m+=d){ u64 p=m-M0; if(cnt[p]==65534) die("count overflow"); cnt[p]++; } }
    for(u64 p=0;p<S;p++) if(cnt[p]) bm[p>>6]|=1ULL<<(p&63);
    int full=0;
    for(u64 n=n0;;n++){ u64 top=ipow(n,K);
      if(!full && top>=M1){ // build histogram
        full=1; first_=last_=-1; curmax=0; valid=0; maxpos=0;
        i64 prev=-1; for(u64 wi=0; wi<NW; wi++){ u64 w=bm[wi]; while(w){ i64 p=wi*64+__builtin_ctzll(w); w&=w-1;
            if(prev<0) first_=p; else { u64 len=p-prev; if(len>=HCAP) die("hist cap"); hist[len]++; if(len>curmax){curmax=len; maxpos=prev; valid=1;} } prev=p; } }
        last_=prev; tracking=1; }
      if(full){ if(first_<0) die("empty full block");
        if(b>0){ u64 cross=M0+first_-prevLast[n]; if(cross>best[n]){ best[n]=cross; pos[n]=prevLast[n]; } }
        while(curmax>0 && !hist[curmax]){ curmax--; valid=0; }
        if(curmax>best[n]){ if(!valid){ u64 q,g; nscan++; if(!scan(S,curmax,&q,&g) || g!=curmax) die("rescan"); maxpos=q; valid=1; }
          best[n]=curmax; pos[n]=M0+maxpos; }
        curLast[n]=M0+last_;
      } else { u64 P=top-M0+1; i64 f=first_one(P);
        if(f>=0){ if(b>0){ u64 cross=M0+f-prevLast[n]; if(cross>best[n]){ best[n]=cross; pos[n]=prevLast[n]; } }
          u64 q,g; while(scan(P,best[n]+1,&q,&g)){ best[n]=g; pos[n]=M0+q; } } }
      if(n==NMAX) break;
      // step n -> n+1 : window (n,2n) -> (n+1,2n+2)
      { u64 d=n+1, m=(M0+d-1)/d*d; if(m<d) m=d; for(; m<=M1; m+=d) dec(m-M0); }
      for(u64 d=2*n; d<=2*n+1; d++){ u64 m=(M0+d-1)/d*d; if(m<d) m=d; for(; m<=M1; m+=d) inc(m-M0); }
    }
    if(full){ // clear histogram cheaply
      memset(hist,0,HCAP*4); }
    u64 *t=prevLast; prevLast=curLast; curLast=t;
    if((b&255)==0) { fprintf(stderr,"block %llu/%llu n0=%llu scans=%llu\n",(unsigned long long)b,(unsigned long long)nb,(unsigned long long)n0,(unsigned long long)nscan); }
  }
  for(u64 n=2;n<=NMAX;n++) printf("%llu %llu %lld\n",(unsigned long long)n,(unsigned long long)best[n],(long long)pos[n]);
  return 0; }
