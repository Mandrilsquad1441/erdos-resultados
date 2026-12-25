/* d311a.c  --  Erdos #311: exact delta(N) = min nonzero |1 - sum_{n in A} 1/n|, A subset of {1..N}.
 *              Program A (C).  Residue reduction + elimination by CRT + meet in the middle.
 *
 * Usage: d311a NLO NHI BASIS [CAP1 [UPPER [ELIM [FORCED]]]]
 *   BASIS   smooth primes, e.g. 2,3,5,7
 *   CAP1    log2 of the largest sorted table (default 25)
 *   UPPER   a real number >= delta(NLO) (an upper bound; the program adds a 1 % margin).  Omitted or >= 1: no bound
 *           (only sensible for small N).  For N > NLO the bound is the value found for N-1 (delta is non-increasing).
 *   ELIM    "-" : no elimination;  "13,17,19" : these primes are eliminated;  "auto40" : automatic choice, until the
 *           remaining search space is below 2^40.
 *   FORCED  "-" or a list such as 143,187 : numbers p*q (two non-basis primes) that must belong to A.
 *           Every other number with two non-basis primes is left out of A.  (The driver run311a.py runs all cases.)
 *
 * Lemma 1.  A subset of {2..N} without numbers having two non-basis primes.  A0 = smooth numbers, L = lcm(A0).
 * Every other n is n = s*q^j (s smooth, q a non-basis prime); M_q = largest power of q that is <= N.  For the multiples
 * of q in A:  L * sum 1/n = G/M_q,  G = sum L*M_q/n (integer),  G = c_q + M_q t_q,  0 <= c_q < M_q.  Then
 *     L*(S(A)-1) = (b + sum t_q + J - L) + eta,   b = sum_{smooth n in A} L/n,   sum_q c_q/M_q = J + eta, |eta| <= 1/2,
 * and eta = 0 only for c = 0.  So if delta(N) < 1/(2L):  delta(N) = min |eta| / L over the residue vectors c != 0
 * for which b + sum t_q + J = L is solvable (b a subset sum of the smooth weights, t_q among the integer parts that
 * occur with residue c_q).
 * Lemma 2 (elimination).  E a set of non-basis primes, P0 = prod M_q (q in E).  If |eta| <= W then
 * y = P0 * sum_{q not in E} c_q/M_q is within P0*W of an integer rho, and c_q = -rho * (P0/M_q)^(-1) mod M_q for q in E.
 * Lemma 3 (forced p*q).  1/(pq) = u/p + v/q - 1 with u = q^(-1) mod p, v = p^(-1) mod q: a forced number adds the
 * fixed weights u*L*M_p/p and v*L*M_q/q to the classes of p and q, and the target becomes L*(1 + number of forced).
 *
 * The program lists ALL residue vectors (primes outside E) with ||y|| <= P0*W by meet in the middle on 64-bit
 * fixed-point fractions rounded down, with an explicit slack larger than the accumulated rounding error (so the
 * filter can only pass too much), completes the primes of E by Lemma 2, orders the candidates by |eta| computed with
 * 384-bit fractions (two different values differ by more than 1/prod M_q > 2^-272 for N <= 208) and takes the first
 * one for which the target is solvable (bitset of smooth subset sums, bitset sum-sets of the t_q).  It prints a
 * witness set; its exact error is recomputed with rational arithmetic by check311.py / run311a.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
typedef unsigned long long u64;
typedef unsigned __int128 u128;

#define MAXP 64
static int N, nbasis, basis[16];
static int is_smooth(int n){ for(int i=0;i<nbasis;i++) while(n%basis[i]==0) n/=basis[i]; return n==1; }
static u64 gcd64(u64 a,u64 b){ while(b){u64 t=a%b;a=b;b=t;} return a; }

/* smooth part */
static int sm[512], nsm; static u64 smw[512]; static u64 L;
/* bitset helpers */
static u64* bs_new(u64 nbits){ return (u64*)calloc(nbits/64+2,8); }
static inline int bs_get(const u64*b,u64 i){ return (b[i>>6]>>(i&63))&1; }
static void bs_orshift(u64*b,u64 nbits,u64 sh){ /* b |= b<<sh, restricted to nbits */
    u64 nw=nbits/64+1, ws=sh>>6; int bsft=sh&63;
    for(long long i=(long long)nw-1;i>=(long long)ws;i--){
        u64 v=b[i-ws]<<bsft; if(bsft && i-(long long)ws-1>=0) v|=b[i-ws-1]>>(64-bsft);
        b[i]|=v;
    }
}
static u64* build_bits(const u64*w,int n,u64*total){ u64 tot=0; for(int i=0;i<n;i++) tot+=w[i];
    u64*b=bs_new(tot+1); b[0]=1; u64 cur=0; for(int i=0;i<n;i++){ cur+=w[i]; bs_orshift(b,cur,w[i]); }
    *total=tot; return b; }
/* recursive reconstruction of a subset of w[0..n) with sum target; returns 1 and sets sel[] */
static int recon(const u64*w,int n,u64 target,char*sel){
    if(n==0) return target==0;
    if(n==1){ if(target==0){sel[0]=0;return 1;} if(target==w[0]){sel[0]=1;return 1;} return 0; }
    int h=n/2; u64 t1,t2; u64*b1=build_bits(w,h,&t1); u64*b2=build_bits(w+h,n-h,&t2);
    int ok=0; u64 x1=0;
    u64 lo = target>t2? target-t2:0, hi = target<t1?target:t1;
    for(u64 x=lo;x<=hi;x++) if(bs_get(b1,x)&&bs_get(b2,target-x)){ok=1;x1=x;break;}
    free(b1);free(b2); if(!ok) return 0;
    if(!recon(w,h,x1,sel)) return 0; return recon(w+h,n-h,target-x1,sel+h);
}

/* per prime data */
typedef struct { int p, M, k; int mult[20]; u64 G[20];
    int nres; int *res;          /* residues present, ascending */
    u64 *phi;                    /* floor(c*2^64/M) */
    u64 shift; int *idxof; int inv; /* forced extra weight; residue -> index; inverse of P0/M mod M */
    u64 *phw; int elim;          /* working fractions floor(((P0*c) mod M)*2^64/M); eliminated flag */
    int *toff, *tcnt; u64 *tval; int *tmask; /* for residue index r: tval[toff[r]..+tcnt[r]) distinct t, tmask a subset */
} PD;
static PD pd[MAXP]; static int np;
static int elimp[MAXP], nelim;
static int forced[8], nforced;

typedef struct { u64 t; int c; int mask; } TR;
static int cmpTR(const void*a,const void*b){ const TR*x=a,*y=b; if(x->c!=y->c) return x->c<y->c?-1:1; if(x->t!=y->t) return x->t<y->t?-1:1; return 0; }
typedef struct { u64 lo,hi; int idx2[MAXP]; } MT;
static int cmpMT(const void*a,const void*b){ u64 x=((const MT*)a)->lo,y=((const MT*)b)->lo; return x<y?-1:x>y; }
typedef struct { u64 s; uint32_t id; } INN;
static int cmpINN(const void*a,const void*b){ u64 x=((const INN*)a)->s,y=((const INN*)b)->s; return x<y?-1:x>y; }
#define CAPIN 23
static int cmpu64(const void*a,const void*b){ u64 x=*(const u64*)a,y=*(const u64*)b; return x<y?-1:x>y; }

/* NL*64-bit fraction floor(c*2^(64 NL)/M) into NL limbs (hi..lo).  NL=6: 384 bits, far below the smallest
   possible difference 1/prod(M_q) > 2^-300 between two distinct values for N <= 208. */
#define NL 6
static void frac192(u64 c,u64 M,u64 out[NL]){ u128 r=c; for(int i=0;i<NL;i++){ u128 num=(r<<64); out[i]=(u64)(num/M); r=num%M; } }
static void add192(u64 a[NL],const u64 b[NL]){ u128 s=0; for(int i=NL-1;i>=0;i--){ s+=(u128)a[i]+b[i]; a[i]=(u64)s; s>>=64; } }
static void neg192(u64 a[NL]){ for(int i=0;i<NL;i++) a[i]=~a[i]; u64 one[NL]; memset(one,0,sizeof one); one[NL-1]=1; add192(a,one); }
static int cmp192(const u64 a[NL],const u64 b[NL]){ for(int i=0;i<NL;i++){ if(a[i]<b[i])return -1; if(a[i]>b[i])return 1;} return 0; }

typedef struct { int ridx[MAXP]; u64 nrm[NL]; int over; long long J; } CAND;
static CAND *cand; static int ncand, capcand;
static int cmpCand(const void*a,const void*b){ return cmp192(((const CAND*)a)->nrm,((const CAND*)b)->nrm); }

static void add_cand(const int*ridx){
    int allzero=1; for(int i=0;i<np;i++) if(pd[i].res[ridx[i]]!=0) allzero=0;
    if(allzero) return;
    if(ncand==capcand){ capcand=capcand?2*capcand:1024; cand=realloc(cand,sizeof(CAND)*capcand); }
    CAND*c=&cand[ncand]; memcpy(c->ridx,ridx,sizeof(int)*np);
    u64 v[NL]; memset(v,0,sizeof v); long double y=0;
    for(int i=0;i<np;i++){ u64 f[NL]; frac192(pd[i].res[ridx[i]],pd[i].M,f); add192(v,f); y+=(long double)pd[i].res[ridx[i]]/pd[i].M; }
    /* v = frac(sum) up to an error < np ulp of 2^-(64 NL) (below the true value) */
    if(v[0]>>63){ neg192(v); c->over=0; c->J=(long long)ceill(y-0.25L); }  /* sum = J - |eta| */
    else { c->over=1; c->J=(long long)floorl(y+0.25L); }
    memcpy(c->nrm,v,sizeof(v)); ncand++;
}

int main(int argc,char**argv){
    if(argc<4){ fprintf(stderr,"usage\n"); return 1; }
    int NLO=atoi(argv[1]), NHI=atoi(argv[2]); int cap1=argc>4?atoi(argv[4]):25;
    { char*s=strdup(argv[3]); for(char*t=strtok(s,",");t;t=strtok(NULL,",")) basis[nbasis++]=atoi(t); }
    double autotarget=-1; if(argc>6 && !strncmp(argv[6],"auto",4)){ autotarget=argv[6][4]?atof(argv[6]+4):46; }
    else if(argc>6 && argv[6][0]!='-'){ char*s=strdup(argv[6]); for(char*t=strtok(s,",");t;t=strtok(NULL,",")) elimp[nelim++]=atoi(t); }
    if(argc>7 && argv[7][0]!='-'){ char*s=strdup(argv[7]); for(char*t=strtok(s,",");t;t=strtok(NULL,",")) forced[nforced++]=atoi(t); }
    long double prev_delta=1.0L; /* upper bound for delta(N-1); 1 = unknown */
    if(argc>5) prev_delta=(long double)atof(argv[5]);
    time_t T0=time(NULL);
    for(N=NLO;N<=NHI;N++){
        /* smooth part */
        nsm=0; L=1; for(int n=2;n<=N;n++) if(is_smooth(n)){ sm[nsm++]=n; L=L/gcd64(L,n)*n; }
        for(int i=0;i<nsm;i++) smw[i]=L/sm[i];
        u64 Btot; u64*B=build_bits(smw,nsm,&Btot);
        /* primes */
        np=0; int dblp[8],dblq[8],ndf=0;
        for(int n=2;n<=N;n++){ if(is_smooth(n)) continue;
            int m=n,p=0; for(int i=0;i<nbasis;i++) while(m%basis[i]==0) m/=basis[i];
            for(int q=2;q<=m;q++) if(m%q==0){p=q;break;}
            int mm=m,e1=0; while(mm%p==0){ mm/=p; e1++; }
            if(mm!=1){ /* n has two non-basis primes: allowed only as n = p*q; it is either forced into A or left out */
                int q2=0; for(int q=2;q<=mm;q++) if(mm%q==0){q2=q;break;}
                if(e1!=1 || mm!=q2 || n!=p*q2){ fprintf(stderr,"N=%d: n=%d not supported\n",N,n); return 2; }
                for(int j=0;j<nforced;j++) if(forced[j]==n){ dblp[ndf]=p; dblq[ndf]=q2; ndf++; }
                continue; }
            int idx=-1; for(int i=0;i<np;i++) if(pd[i].p==p) idx=i;
            if(idx<0){ idx=np++; pd[idx].p=p; pd[idx].k=0; pd[idx].shift=0; int M=p; while((long long)M*p<=N) M*=p; pd[idx].M=M; }
            pd[idx].mult[pd[idx].k++]=n;
        }
        if(ndf!=nforced){ fprintf(stderr,"N=%d: a forced number is not a product of two non-basis primes <= N\n",N); return 2; }
        for(int j=0;j<ndf;j++){ /* 1/(pq) = u/p + v/q - 1 with u = q^{-1} mod p, v = p^{-1} mod q */
            int p=dblp[j],q=dblq[j],u=0,v=0; for(int x=1;x<p;x++) if((long long)x*q%p==1) u=x; for(int x=1;x<q;x++) if((long long)x*p%q==1) v=x;
            if((long long)u*q+(long long)v*p!=1+(long long)p*q){ fprintf(stderr,"partial fraction error\n"); return 2; }
            for(int i=0;i<np;i++){ if(pd[i].p==p) pd[i].shift+=(u64)u*L*(pd[i].M/p); if(pd[i].p==q) pd[i].shift+=(u64)v*L*(pd[i].M/q); } }
        double log2prod=0;
        for(int i=0;i<np;i++){ PD*d=&pd[i]; int k=d->k; if(k>18){fprintf(stderr,"k too big\n");return 2;}
            for(int j=0;j<k;j++){ u128 num=(u128)L*d->M; if(num%d->mult[j]){fprintf(stderr,"non-integer weight\n");return 2;} d->G[j]=(u64)(num/d->mult[j]); }
            int ns=1<<k; TR*tr=malloc(sizeof(TR)*ns);
            for(int m=0;m<ns;m++){ u64 g=d->shift; for(int j=0;j<k;j++) if(m>>j&1) g+=d->G[j]; tr[m].c=(int)(g%d->M); tr[m].t=g/d->M; tr[m].mask=m; }
            qsort(tr,ns,sizeof(TR),cmpTR);
            d->res=malloc(sizeof(int)*ns); d->phi=malloc(8*ns); d->toff=malloc(sizeof(int)*ns); d->tcnt=malloc(sizeof(int)*ns);
            d->tval=malloc(8*ns); d->tmask=malloc(sizeof(int)*ns); d->nres=0; int nt=0;
            for(int m=0;m<ns;m++){
                if(m==0||tr[m].c!=tr[m-1].c){ d->res[d->nres]=tr[m].c; d->phi[d->nres]=(u64)((((u128)tr[m].c)<<64)/d->M); d->toff[d->nres]=nt; d->tcnt[d->nres]=0; d->nres++; }
                else if(tr[m].t==tr[m-1].t) continue;
                d->tval[nt]=tr[m].t; d->tmask[nt]=tr[m].mask; nt++; d->tcnt[d->nres-1]++;
            }
            d->idxof=malloc(sizeof(int)*d->M); for(int c=0;c<d->M;c++) d->idxof[c]=-1; for(int r=0;r<d->nres;r++) d->idxof[d->res[r]]=r;
            free(tr); log2prod+=log2((double)d->nres);
        }
        /* split primes: group 1 greedily up to 2^cap1 (largest residue counts first) */
        /* elimination (Lemma 2): primes in the list are removed from the search by multiplying by P0 = prod M_q */
        if(autotarget>=0){ /* automatic choice of the eliminated primes: cheapest inflation log(M/|R|) per bit log|R| first,
                               until the remaining search space is below 2^autotarget, keeping P0*W < 2^-7 */
            int ord[MAXP]; double cost[MAXP]; for(int i=0;i<np;i++){ ord[i]=i; cost[i]=log((double)pd[i].M/pd[i].nres)/log((double)(pd[i].nres>1?pd[i].nres:2)); }
            for(int i=0;i<np;i++) for(int j=i+1;j<np;j++) if(cost[ord[j]]<cost[ord[i]]){int t=ord[i];ord[i]=ord[j];ord[j]=t;}
            double trem=log2prod; long double pw=prev_delta*(long double)L*1.01L; nelim=0;
            for(int ii=0;ii<np && trem>autotarget;ii++){ int i=ord[ii]; if(pd[i].nres<2) continue; if(pw*pd[i].M>0.0078125L) continue;
                elimp[nelim++]=pd[i].p; pw*=pd[i].M; trem-=log2((double)pd[i].nres); }
        }
        int ge[MAXP],ne=0; u128 P0=1; long double P0ld=1;
        for(int i=0;i<np;i++){ pd[i].elim=0; for(int j=0;j<nelim;j++) if(elimp[j]==pd[i].p){ pd[i].elim=1; ge[ne++]=i; P0*=pd[i].M; P0ld*=pd[i].M; } }
        if(P0ld>1e30L){ fprintf(stderr,"P0 too large\n"); return 6; }
        for(int a=0;a<ne;a++){ PD*d=&pd[ge[a]]; int pm=(int)((P0/d->M)%d->M); d->inv=0; for(int x=1;x<d->M;x++) if((long long)pm*x%d->M==1) d->inv=x;
            if(d->M>1 && d->inv==0 && ne>0 && !(d->M==1)){ if(pm%d->p==0){ fprintf(stderr,"inverse error\n"); return 6; } } }
        for(int i=0;i<np;i++){ PD*d=&pd[i]; d->phw=malloc(8*d->nres);
            for(int r=0;r<d->nres;r++){ u64 c2=(u64)(((u128)(P0%d->M)*d->res[r])%d->M); d->phw[r]=(u64)((((u128)c2)<<64)/d->M); } }
        int order[MAXP],no=0; for(int i=0;i<np;i++) if(!pd[i].elim) order[no++]=i;
        for(int i=0;i<no;i++) for(int j=i+1;j<no;j++) if(pd[order[j]].nres>pd[order[i]].nres){int t=order[i];order[i]=order[j];order[j]=t;}
        int g1[MAXP],n1=0,g2[MAXP],n2=0; double l1=0;
        for(int ii=0;ii<no;ii++){ int i=order[ii]; double l=log2((double)pd[i].nres); if(l1+l<=cap1){ g1[n1++]=i; l1+=l; } else g2[n2++]=i; }
        u64 sz1=1; for(int i=0;i<n1;i++) sz1*=pd[g1[i]].nres;
        u64 sz2=1; for(int i=0;i<n2;i++) sz2*=pd[g2[i]].nres;
        /* window in 2^-64 units */
        long double wreal = prev_delta*(long double)L*1.01L*P0ld*18446744073709551616.0L + 4;
        if(ne>0 && (prev_delta>=1.0L || wreal>4e18L)){ fprintf(stderr,"N=%d: window too wide for elimination\n",N); return 6; }
        u64 Wf2 = (prev_delta>=1.0L || wreal>4e18L)? (u64)4e18 : (u64)wreal;   /* window for the eliminated problem: P0*W */
        u64 slack = np+1;
        /* enumerate group 1 */
        u64*K=malloc(8*sz1);
        { int idx[MAXP]; memset(idx,0,sizeof idx); u64 s=0; for(int i=0;i<n1;i++) s+=pd[g1[i]].phw[0];
          for(u64 e=0;e<sz1;e++){ K[e]=s; int j=0; while(j<n1){ PD*d=&pd[g1[j]]; s-=d->phw[idx[j]]; idx[j]++; if(idx[j]<d->nres){ s+=d->phw[idx[j]]; break;} idx[j]=0; s+=d->phw[0]; j++; } } }
        qsort(K,sz1,8,cmpu64);
        /* bucket index on top bits */
        int bb=0; while(((u64)1<<bb)<sz1 && bb<26) bb++; if(bb<1) bb=1;
        u64 nb=(u64)1<<bb; uint32_t*bst=malloc(4*(nb+1));
        { u64 e=0; for(u64 b=0;b<nb;b++){ while(e<sz1 && (K[e]>>(64-bb))<b) e++; bst[b]=(uint32_t)e; } bst[nb]=(uint32_t)sz1; }
        /* enumerate group 2, collect (key1 range, idx2 combos) matches */
        MT*mt=NULL; int nmt=0,capmt=0;
        { /* group 2 = inner (sums sorted, so that the look-ups in K sweep upwards) x outer (odometer) */
          int gin[MAXP],nin=0,gout[MAXP],nout=0; double lin=0;
          for(int i=0;i<n2;i++){ double l=log2((double)pd[g2[i]].nres); if(lin+l<=CAPIN){ gin[nin++]=g2[i]; lin+=l; } else gout[nout++]=g2[i]; }
          for(int i=0;i<nin;i++) g2[i]=gin[i]; for(int i=0;i<nout;i++) g2[nin+i]=gout[i];
          u64 szin=1; for(int i=0;i<nin;i++) szin*=pd[gin[i]].nres;
          u64 szout=1; for(int i=0;i<nout;i++) szout*=pd[gout[i]].nres;
          INN*in=malloc(sizeof(INN)*szin);
          { int idx[MAXP]; memset(idx,0,sizeof idx); u64 s=0; for(int i=0;i<nin;i++) s+=pd[gin[i]].phw[0];
            for(u64 e=0;e<szin;e++){ in[e].s=s; in[e].id=(uint32_t)e; int j=0; while(j<nin){ PD*d=&pd[gin[j]]; s-=d->phw[idx[j]]; idx[j]++; if(idx[j]<d->nres){ s+=d->phw[idx[j]]; break;} idx[j]=0; s+=d->phw[0]; j++; } } }
          qsort(in,szin,sizeof(INN),cmpINN);
          u64 width=2*Wf2+slack;
          int idx[MAXP]; memset(idx,0,sizeof idx); u64 so=0; for(int i=0;i<nout;i++) so+=pd[gout[i]].phw[0];
          for(u64 eo=0;eo<szout;eo++){
            for(long long jj=(long long)szin-1;jj>=0;jj--){
              u64 s=so+in[jj].s;
              u64 lo=(u64)0-s-Wf2-slack, hi=lo+width; /* need K in [lo,hi] mod 2^64 */
              int hit=0;
              if(hi>=lo){ u64 b=lo>>(64-bb); u64 i=bst[b]; while(i<sz1 && K[i]<lo) i++; if(i<sz1 && K[i]<=hi) hit=1; }
              else { if(K[sz1-1]>=lo || K[0]<=hi) hit=1; }
              if(hit){ if(nmt==capmt){capmt=capmt?2*capmt:256; mt=realloc(mt,sizeof(MT)*capmt);} mt[nmt].lo=lo; mt[nmt].hi=hi;
                       u64 id=in[jj].id; for(int i=0;i<nin;i++){ mt[nmt].idx2[i]=(int)(id%pd[gin[i]].nres); id/=pd[gin[i]].nres; }
                       for(int i=0;i<nout;i++) mt[nmt].idx2[nin+i]=idx[i]; nmt++;
                       if(nmt>400000){ fprintf(stderr,"too many matches\n"); return 3; } }
            }
            int j=0; while(j<nout){ PD*d=&pd[gout[j]]; so-=d->phw[idx[j]]; idx[j]++; if(idx[j]<d->nres){ so+=d->phw[idx[j]]; break;} idx[j]=0; so+=d->phw[0]; j++; }
          }
          free(in); }
        /* recover group-1 combos: re-enumerate group 1 and look every key up in the match ranges (sorted by lo) */
        ncand=0;
        if(nmt>0){
            u64 width=2*Wf2+slack;
            qsort(mt,nmt,sizeof(MT),cmpMT);
            int nnw=nmt; while(nnw>0 && mt[nnw-1].hi<mt[nnw-1].lo) nnw--;   /* wrapping ranges have the largest lo */
            for(int m=0;m<nnw;m++) if(mt[m].hi<mt[m].lo){ fprintf(stderr,"range order error\n"); return 7; }
            int idx[MAXP]; memset(idx,0,sizeof idx); u64 s=0; for(int i=0;i<n1;i++) s+=pd[g1[i]].phw[0];
            for(u64 e=0;e<sz1;e++){
                u64 a=s>=width? s-width:0; int lo_i=0,hi_i=nnw; while(lo_i<hi_i){ int mid=(lo_i+hi_i)/2; if(mt[mid].lo<a) lo_i=mid+1; else hi_i=mid; }
                for(int pass=0;pass<2;pass++){
                  int m0= pass==0? lo_i : nnw, m1= pass==0? nnw : nmt;
                  for(int m=m0;m<m1;m++){ u64 lo=mt[m].lo,hi=mt[m].hi; if(pass==0 && lo>s) break;
                    int in = (hi>=lo)? (s>=lo&&s<=hi) : (s>=lo||s<=hi);
                    if(in){ int ridx[MAXP]; for(int i=0;i<n1;i++) ridx[g1[i]]=idx[i]; for(int i=0;i<n2;i++) ridx[g2[i]]=mt[m].idx2[i];
                        /* residues of the eliminated primes by the Chinese remainder theorem */
                        u128 tot=0; for(int i=0;i<np;i++) if(!pd[i].elim) tot+=pd[i].phw[ridx[i]];
                        u64 kk=(u64)((tot+((u128)1<<63))>>64); int ok=1;
                        for(int x=0;x<ne&&ok;x++){ PD*de=&pd[ge[x]]; u64 Mq=de->M; u64 rm=kk%Mq;
                            for(int i=0;i<np;i++) if(!pd[i].elim){ u128 ip=(P0*(u128)pd[i].res[ridx[i]])/pd[i].M; rm=(rm+(u64)(ip%Mq))%Mq; }
                            int c=(int)((((Mq-rm)%Mq)*(u64)de->inv)%Mq); int ix=de->idxof[c]; if(ix<0) ok=0; else ridx[ge[x]]=ix; }
                        if(ok) add_cand(ridx);
                    } } }
                int j=0; while(j<n1){ PD*d=&pd[g1[j]]; s-=d->phw[idx[j]]; idx[j]++; if(idx[j]<d->nres){ s+=d->phw[idx[j]]; break;} idx[j]=0; s+=d->phw[0]; j++; }
            }
        }
        int nmtsave=nmt; free(K); free(bst); free(mt);
        qsort(cand,ncand,sizeof(CAND),cmpCand);
        /* feasibility in ascending order of |eta| */
        int found=0; int ntested=0;
        for(int ci=0;ci<ncand && !found;ci++){ CAND*c=&cand[ci]; ntested++;
            /* sumset of t over primes as bitsets, layered for backtracking */
            u64 **lay=malloc(sizeof(u64*)*(np+1)); u64 *ln=malloc(sizeof(u64)*(np+1)); /* ln = max sum so far */
            lay[0]=bs_new(1); lay[0][0]=1; ln[0]=0;
            for(int i=0;i<np;i++){ PD*d=&pd[i]; int r=c->ridx[i]; int cnt=d->tcnt[r];
                u64 tmax=0; for(int q=0;q<cnt;q++) if(d->tval[d->toff[r]+q]>tmax) tmax=d->tval[d->toff[r]+q];
                ln[i+1]=ln[i]+tmax; u64*nx=bs_new(ln[i+1]+1); u64 ow=ln[i]/64+1;
                for(int q=0;q<cnt;q++){ u64 t=d->tval[d->toff[r]+q]; u64 ws=t>>6; int sh=t&63;
                    for(u64 w=0;w<ow;w++){ u64 v=lay[i][w]; if(!v) continue; nx[w+ws]|=v<<sh; if(sh) nx[w+ws+1]|=v>>(64-sh); } }
                lay[i+1]=nx; }
            long long base=(long long)L*(1+nforced)-c->J; /* need b + u = base */
            for(u64 a=0;a<=ln[np] && !found;a++){ if(!bs_get(lay[np],a)) continue; long long b=base-(long long)a; if(b<0||(u64)b>Btot) continue;
                if(bs_get(B,(u64)b)){
                    /* backtrack t's */
                    u64 u=a; int tmasks[MAXP];
                    for(int i=np-1;i>=0;i--){ PD*d=&pd[i]; int r=c->ridx[i]; int ok=0;
                        for(int q=0;q<d->tcnt[r]&&!ok;q++){ u64 t=d->tval[d->toff[r]+q]; if(t>u) continue; u64 rest=u-t;
                            if(rest<=ln[i] && bs_get(lay[i],rest)){ tmasks[i]=d->tmask[d->toff[r]+q]; u=rest; ok=1; } }
                        if(!ok){ fprintf(stderr,"backtrack failure\n"); return 4; } }
                    char sel[512]; if(!recon(smw,nsm,(u64)b,sel)){ fprintf(stderr,"recon failure\n"); return 4; }
                    long double eta=ldexpl((long double)c->nrm[0],-64)+ldexpl((long double)c->nrm[1],-128);
                    prev_delta=eta/(long double)L;
                    printf("N=%d side=%s approx=%.12Le mlogd/N=%.6Lf t=%lds L=%llu np=%d ne=%d nmt=%d log2prod=%.2f sz1=%llu sz2=%llu ncand=%d tested=%d A=",
                        N,c->over?"over":"under",prev_delta,-logl(prev_delta)/N,(long)(time(NULL)-T0),L,np,ne,nmtsave,log2prod,sz1,sz2,ncand,ntested);
                    int first=1; int out[600],no=0;
                    for(int i=0;i<nsm;i++) if(sel[i]) out[no++]=sm[i];
                    for(int i=0;i<np;i++) for(int j=0;j<pd[i].k;j++) if(tmasks[i]>>j&1) out[no++]=pd[i].mult[j];
                    for(int j=0;j<nforced;j++) out[no++]=forced[j];
                    for(int i=0;i<no;i++) for(int j=i+1;j<no;j++) if(out[j]<out[i]){int t=out[i];out[i]=out[j];out[j]=t;}
                    for(int i=0;i<no;i++){ printf(first?"%d":",%d",out[i]); first=0; }
                    printf("\n"); fflush(stdout); found=1;
                } }
            for(int i=0;i<=np;i++) free(lay[i]); free(lay); free(ln);
        }
        if(!found){ printf("N=%d NONE ncand=%d window2=%llu\n",N,ncand,Wf2); fflush(stdout); }
        if(found && prev_delta*(long double)L>=0.5L){ printf("N=%d WARNING: delta*L>=1/2, reduction not valid\n",N); }
        free(B);
        for(int i=0;i<np;i++){ free(pd[i].res);free(pd[i].phi);free(pd[i].phw);free(pd[i].idxof);free(pd[i].toff);free(pd[i].tcnt);free(pd[i].tval);free(pd[i].tmask); }
    }
    return 0;
}
