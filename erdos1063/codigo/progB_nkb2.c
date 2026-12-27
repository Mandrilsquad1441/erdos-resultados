/* Program B v2 (independent of program A). Candidate enumeration for Erdos #1063 from the
   elementary Lemma U of the write-up; the final decision is made by literal.py (C(n,k) mod (n-i)).
   Lemma U: if n >= 2k has exception e (all n-i, i != e, divide C(n,k)), then for every prime p <= k,
   with J = floor(log_p k), L = floor(log_p max(e,k-1-e)), tau(n) = #{1<=j<=J : n mod p^j < k mod p^j}:
       tau(n) = J,   or   v_p(n-e) >= max(L+1, L+J-tau(n)).
   Lemma N1: if p^a || k, a >= 1, then v_p(n-e) >= a+L.
   For p | k, tau(n) = J is impossible, and if L+1 >= J then tau(n) = tau(e), so n == e mod p^E_p.
   For p !| k, L+1 >= J, so n mod p^J lies in A_p = {r : tau(r) = J} U {e mod p^J}.
   Usage: nkb2 k X_decimal [side_bits] [e_lo e_hi]   -> lines "CAND k n e" */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128; typedef unsigned long long u64;
static u128 parse(const char*s){u128 x=0; while(*s){x=x*10+(u128)(*s-'0'); s++;} return x;}
static void out(u128 x,char*b){char t[64];int l=0; if(!x){strcpy(b,"0");return;} while(x){t[l++]='0'+(int)(x%10);x/=10;} for(int i=0;i<l;i++)b[i]=t[l-1-i]; b[l]=0;}
static int isprime(int a){ if(a<2) return 0; for(int b=2;b*b<=a;b++) if(a%b==0) return 0; return 1; }
static u64 mulm(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 invm(u64 a,u64 m){ __int128 t=0,nt=1,r=m,nr=a%m; while(nr){ __int128 q=r/nr,x; x=t-q*nt;t=nt;nt=x; x=r-q*nr;r=nr;nr=x;} if(r!=1){fprintf(stderr,"inv fail\n");exit(2);} if(t<0)t+=m; return (u64)t; }
static int cmp64(const void*a,const void*b){u64 x=*(const u64*)a,y=*(const u64*)b; return x<y?-1:x>y;}
static int K; static int pr[200], npr, Jp[200]; static u64 pw[200][40];
static int tau_of(u128 n,int i){ int c=0; for(int j=1;j<=Jp[i];j++){ u64 q=pw[i][j]; if((u64)(n%q) < (u64)(K%q)) c++; } return c; }
static int vp128(u128 x,int p,int cap){ int v=0; while(v<cap && x%p==0){ x/=p; v++; } return v; }
int main(int argc,char**argv){
  int k=atoi(argv[1]); K=k; u128 X=parse(argv[2]); double side= argc>3?atof(argv[3]):20;
  int elo= argc>4?atoi(argv[4]):0, ehi= argc>5?atoi(argv[5]):k-1;
  for(int p=2;p<=k;p++) if(isprime(p)){ pr[npr]=p; int J=0; u64 q=1; pw[npr][0]=1; while(q*p<=(u64)k){ q*=p; J++; pw[npr][J]=q; } 
      for(int j=J+1;j<40 && pw[npr][j-1] < (1ULL<<56);j++) pw[npr][j]=pw[npr][j-1]*p; Jp[npr]=J; npr++; }
  long long ncand=0;
  for(int e=elo;e<=ehi;e++){
    int mx = e>k-1-e? e : k-1-e;
    int Lp[200]; for(int i=0;i<npr;i++){ int L=0; u64 q=pr[i]; while(q<=(u64)mx){L++; q*=pr[i];} Lp[i]=L; }
    u128 D=1;
    for(int i=0;i<npr;i++){ int p=pr[i]; if(k%p) continue; int a=0,kk=k; while(kk%p==0){kk/=p;a++;}
      int E=a+Lp[i]; if(Lp[i]+1>E) E=Lp[i]+1;
      if(Lp[i]+1>=Jp[i]){ int te=tau_of((u128)e,i); if(Lp[i]+Jp[i]-te>E) E=Lp[i]+Jp[i]-te; }
      for(int j=0;j<E;j++) D*=p; }
    if((u128)e> X) continue;
    u128 T=(X-(u128)e)/D;
    /* primes not dividing k: allowed n mod p^J */
    int idx[200],nb=0; int cnt[200]; double ratio[200]; static u64 *AL[200];
    for(int i=0;i<npr;i++){ int p=pr[i]; if(k%p==0) continue; u64 q=pw[i][Jp[i]];
      if(Lp[i]+1<Jp[i]){ fprintf(stderr,"unexpected L+1<J\n"); exit(5);} 
      u64 *lst=malloc(sizeof(u64)*q); int c=0; u64 er=(u64)e%q;
      for(u64 r=0;r<q;r++){ int ok=(r==er); if(!ok){ int tc=0; for(int j=1;j<=Jp[i];j++) if(r%pw[i][j] < (u64)k%pw[i][j]) tc++; ok=(tc==Jp[i]); } if(ok) lst[c++]=r; }
      AL[nb]=lst; idx[nb]=i; cnt[nb]=c; ratio[nb]= c<=1? 1e9 : log((double)q/c)/log((double)c); nb++; }
    int ord[200]; for(int i=0;i<nb;i++) ord[i]=i;
    for(int i=0;i<nb;i++) for(int j=i+1;j<nb;j++) if(ratio[ord[j]]>ratio[ord[i]]){int t=ord[i];ord[i]=ord[j];ord[j]=t;}
    int g1[200],n1=0,g2[200],n2=0,used[200]={0}; double l1=0,l2=0; u128 M1=1; u64 M2=1;
    for(int ii=0;ii<nb;ii++){ int b=ord[ii]; double lc=log2((double)cnt[b]); u64 q=pw[idx[b]][Jp[idx[b]]];
      if((double)M1*(double)M2 > (double)T*1048576.0) break;
      if(log2((double)q/cnt[b])<0.01) continue;
      if(l2<=l1 && l2+lc<=side && (u128)M2*q < ((u128)1<<62)){ g2[n2++]=b; l2+=lc; M2*=q; used[b]=1; }
      else if(l1+lc<=side && M1*q < ((u128)1<<100)){ g1[n1++]=b; l1+=lc; M1*=q; used[b]=1; }
      else if(l2+lc<=side && (u128)M2*q < ((u128)1<<62)){ g2[n2++]=b; l2+=lc; M2*=q; used[b]=1; } }
    /* t-residue lists: t == (r-e)*D^{-1} mod q */
    long long su=1; for(int i=0;i<n1;i++) su*=cnt[g1[i]];
    long long sv=1; for(int i=0;i<n2;i++) sv*=cnt[g2[i]];
    u128 *U=malloc(sizeof(u128)*su); long long nu=1; U[0]=0; u128 Mc=1;
    for(int a=0;a<n1;a++){ int b=g1[a]; u64 q=pw[idx[b]][Jp[idx[b]]]; u64 Di=invm((u64)(D%q),q); u64 im=invm((u64)(Mc%q),q);
      u128 *N=malloc(sizeof(u128)*nu*cnt[b]); long long nn=0;
      for(long long l=0;l<nu;l++){ u64 xm=(u64)(U[l]%q); for(int j=0;j<cnt[b];j++){ u64 tr=mulm((AL[b][j]+q-((u64)e%q))%q,Di,q); u64 y=mulm((tr+q-xm)%q,im,q); N[nn++]=U[l]+Mc*(u128)y; } }
      free(U); U=N; nu=nn; Mc*=q; }
    u64 *W=malloc(sizeof(u64)*sv); long long nw=1; W[0]=0; u64 Mc2=1;
    for(int a=0;a<n2;a++){ int b=g2[a]; u64 q=pw[idx[b]][Jp[idx[b]]]; u64 Di=invm((u64)(D%q),q); u64 im=invm(Mc2%q,q);
      u64 *N=malloc(sizeof(u64)*nw*cnt[b]); long long nn=0;
      for(long long l=0;l<nw;l++){ u64 xm=W[l]%q; for(int j=0;j<cnt[b];j++){ u64 tr=mulm((AL[b][j]+q-((u64)e%q))%q,Di,q); u64 y=mulm((tr+q-xm)%q,im,q); N[nn++]=W[l]+Mc2*y; } }
      free(W); W=N; nw=nn; Mc2*=q; }
    u64 inv1 = M2>1? invm((u64)(M1%M2),M2) : 0;
    for(long long l=0;l<nw;l++) W[l]= M2>1? mulm(W[l],inv1,M2):0;
    qsort(W,nw,sizeof(u64),cmp64);
    #define CHECK_T(tt) { u128 n=(u128)e+D*(tt); int ok= n>=(u128)(2*k); \
      for(int b2=0;b2<nb && ok;b2++) if(!used[b2]){ u64 q=pw[idx[b2]][Jp[idx[b2]]]; u64 r=(u64)(n%q); int f=0; for(int j=0;j<cnt[b2];j++) if(AL[b2][j]==r){f=1;break;} ok=f; } \
      for(int b2=0;b2<nb && ok;b2++){ int i=idx[b2]; int tc=tau_of(n,i); if(tc!=Jp[i]){ int need=Lp[i]+1; if(Lp[i]+Jp[i]-tc>need) need=Lp[i]+Jp[i]-tc; \
           u128 dd = n-(u128)e; if(vp128(dd,pr[i],need) < need) ok=0; } } \
      if(ok){ char bf[64]; out(n,bf); printf("CAND %d %s %d\n",k,bf,e); ncand++; } }
    for(long long a=0;a<nu;a++){ u128 x1=U[a]; if(x1>T) continue;
      u128 Ymax=(T-x1)/M1; u64 c = M2>1? mulm((u64)(x1%M2),inv1,M2):0;
      if(Ymax >= (u128)M2){ for(long long b=0;b<nw;b++){ u64 y0=(W[b]+M2-c)%M2; for(u128 y=y0; y<=Ymax; y+=M2){ u128 t=x1+M1*y; CHECK_T(t) } } continue; }
      u64 Ym=(u64)Ymax; u64 lo=c; u128 hi=(u128)c+Ym; int nr=1; u64 A0=lo,B0,A1=0,B1=0;
      if(hi>=M2){ B0=M2-1; A1=0; B1=(u64)(hi-M2); nr=2; } else B0=(u64)hi;
      for(int r=0;r<nr;r++){ u64 A= r? A1:A0, B= r? B1:B0; long long Lb=0,Rb=nw; while(Lb<Rb){long long m=(Lb+Rb)/2; if(W[m]<A) Lb=m+1; else Rb=m;}
        for(long long b=Lb;b<nw && W[b]<=B;b++){ u64 y=(W[b]+M2-c)%M2; u128 t=x1+M1*(u128)y; CHECK_T(t) } }
    }
    free(U); free(W); for(int b=0;b<nb;b++) free(AL[b]);
  }
  fprintf(stderr,"B2 k=%d candidates=%lld\n",k,ncand);
  return 0;
}
