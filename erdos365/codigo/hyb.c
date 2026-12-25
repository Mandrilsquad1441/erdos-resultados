// Erdos 365 / OEIS A175155: all m <= M with m^2+1 powerful (m^2+1 = x^2 y^3, y squarefree).
// Side CF : every squarefree y <= Y0 (odd, no prime factor = 3 mod 4): all convergents p/q of sqrt(y) with p<=M,
//           p^2 - y q^2 = -1 and y | q.
// Side A  : every Gaussian A=a+bi (a>=1,b>=0, N(A) <= X0) and every B=c+di with Im(A^2 B^3)=1, N(A)^2 N(B)^3 <= M^2+1.
// usage: hyb M Y0 [which]   which: 3 both (default), 1 CF only, 2 A only
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128; typedef __int128 i128; typedef uint64_t u64; typedef int64_t i64;
static void pr128(u128 v, char *s){ char t[50]; int n=0; if(!v){strcpy(s,"0");return;} while(v){t[n++]='0'+(int)(v%10); v/=10;} for(int i=0;i<n;i++) s[i]=t[n-1-i]; s[n]=0; }
static u128 parse(const char*s){ u128 v=0; const char*e=strchr(s,'e'); if(e){ v=(u128)atoll(s); int k=atoi(e+1); while(k--) v*=10; return v;} while(*s) v=v*10+(*s++-'0'); return v; }
static u64 isqrt64(u64 n){ u64 r=(u64)sqrtl((long double)n); while((u128)r*r>n) r--; while((u128)(r+1)*(r+1)<=n) r++; return r; }
static u128 M; static u64 nfound=0;
static void report(const char*side, u128 m, u64 x, u64 y){ char s[50]; pr128(m,s); printf("FOUND %s m=%s x=%llu y=%llu\n",side,s,(unsigned long long)x,(unsigned long long)y); fflush(stdout); nfound++; }

static u64 cf_runs=0, cf_steps=0;
static void cf_side(u64 Y0){
  u64 R=isqrt64(Y0)+1; // sieve primes up to R
  char *isc=calloc(R+1,1); u64 *pr=malloc(sizeof(u64)*(R/2+10)); int np=0;
  for(u64 i=2;i<=R;i++){ if(!isc[i]){ pr[np++]=i; for(u64 j=i*i;j<=R;j+=i) isc[j]=1; } }
  const u64 SEG=1u<<22; unsigned char *bad=malloc(SEG);
  for(u64 lo=2; lo<=Y0; lo+=SEG){
    u64 hi=lo+SEG-1; if(hi>Y0) hi=Y0; u64 len=hi-lo+1; memset(bad,0,len);
    for(u64 v=(lo+1)/2*2; v<=hi; v+=2) bad[v-lo]=1;            // even y impossible
    for(int k=1;k<np;k++){ u64 p=pr[k]; if(p*p>hi && (p&3)==1) break;
      if((p&3)==3){ if(p>hi) break; for(u64 v=(lo+p-1)/p*p; v<=hi; v+=p) bad[v-lo]=1; }  // -1 not a QR mod p
      else { u64 p2=p*p; if(p2>hi) continue; for(u64 v=(lo+p2-1)/p2*p2; v<=hi; v+=p2) bad[v-lo]=1; } // not squarefree
    }
    for(u64 idx=0; idx<len; idx++){ if(bad[idx]) continue; u64 y=lo+idx;
      u64 a0=isqrt64(y); if(a0*a0==y) continue; cf_runs++;
      u64 mm=0,d=1,a=a0; u128 p0=1,p1=a0; u64 q0=0,q1=1%y; 
      int seen=0;
      for(unsigned j=1;;j++){
        mm=d*a-mm; d=(y-mm*mm)/d; a=(a0+mm)/d; cf_steps++;
        if(d==1){ if(j&1){ seen=1; if(q1==0){ // p1^2 - y q1^2 = -1 with y | q1
                     report("CF",p1,0,y); } }
                  else if(!seen) break; }   // first return of d=1 at even index: period even, negative Pell unsolvable
        u128 p2=(u128)a*p1+p0; if(p2>M) break; p0=p1; p1=p2;
        u64 q2=(u64)(((u128)a*q1+q0)%y); q0=q1; q1=q2;
      }
    }
  }
  free(isc); free(pr); free(bad);
}

static i64 U,V; static i128 cc;
static inline i128 g(i64 d){ i128 D=d; return (i128)U*(3*cc*cc*D - D*D*D) + (i128)V*(cc*cc*cc - 3*cc*D*D) - 1; }
static i64 fdiv(i128 n, i128 d){ if(d<0){n=-n;d=-d;} i128 q=n/d; if(n%d!=0 && n<0) q--; return (i64)q; }
static u64 a_pairs=0;
static void a_hit(i64 a,i64 b,i64 c,i64 d){
  i128 A=a,B=b,C=c,D=d; i128 re2=A*A-B*B, im2=2*A*B; i128 re3=C*C*C-3*C*D*D, im3=3*C*C*D-D*D*D;
  i128 re=re2*re3-im2*im3, im=re2*im3+im2*re3; if(im!=1){ printf("BUG im\n"); exit(1);} if(re<0) re=-re;
  u64 x=(u64)(A*A+B*B), y=(u64)(C*C+D*D);
  if((u128)re>M) return;
  if(re==0) return; // m=0 trivial
  if((u128)re*(u128)re+1 != (u128)x*x*(u128)y*y*y){ printf("BUG norm\n"); exit(1);} 
  report("A ",(u128)re,x,y);
}
static void a_side(u64 Y0){
  u128 M2=M*M+1; u128 T0=M2/((u128)Y0*Y0*Y0); u64 X0=isqrt64((u64)T0); while((u128)(X0+1)*(X0+1)<=T0) X0++;
  printf("A-side: X0=%llu\n",(unsigned long long)X0);
  for(i64 a=1;(u64)(a*a)<=X0;a++) for(i64 b=0;(u64)(a*a+b*b)<=X0;b++){
    if(a==b) continue;               // then A^2 = 2a^2 i, Im(A^2B^3) even
    U=a*a-b*b; V=2*a*b; u64 x=a*a+b*b;
    u128 T=M2/((u128)x*x); u64 Ymax=(u64)cbrtl((long double)T);
    while((u128)Ymax*Ymax*Ymax>T) Ymax--; while((u128)(Ymax+1)*(Ymax+1)*(Ymax+1)<=T) Ymax++;
    i64 C=(i64)isqrt64(Ymax);
    for(i64 c=-C;c<=C;c++){ a_pairs++; cc=c; i64 D=(i64)isqrt64(Ymax-(u64)(c*c));
      i64 bp[6]; int nb=0; bp[nb++]=-D; bp[nb++]=D;
      i64 f1=fdiv((i128)c*(a-b),a+b), f2=fdiv(-(i128)c*(a+b),a-b);
      i64 cand[4]={f1,f1+1,f2,f2+1};
      for(int k=0;k<4;k++){ i64 v=cand[k]; if(v>-D && v<D) bp[nb++]=v; }
      for(int i=1;i<nb;i++){ i64 v=bp[i]; int j=i-1; while(j>=0&&bp[j]>v){bp[j+1]=bp[j];j--;} bp[j+1]=v; }
      i128 gl=g(bp[0]); if(gl==0) a_hit(a,b,c,bp[0]);
      for(int i=1;i<nb;i++){ if(bp[i]==bp[i-1]) continue; i64 L=bp[i-1],Rr=bp[i]; i128 gr=g(Rr); if(gr==0) a_hit(a,b,c,Rr);
        if((gl<0&&gr>0)||(gl>0&&gr<0)){ i64 lo=L,hi=Rr; int sl=gl<0?-1:1;
          while(hi-lo>1){ i64 mid=lo+(hi-lo)/2; i128 gm=g(mid); if(gm==0){ a_hit(a,b,c,mid); break;} if((gm<0?-1:1)==sl) lo=mid; else hi=mid; } }
        gl=gr; }
    }
  }
}
int main(int argc,char**argv){ M=parse(argv[1]); u64 Y0=(u64)parse(argv[2]); int which=argc>3?atoi(argv[3]):3;
  char s[50]; pr128(M,s); printf("M=%s Y0=%llu which=%d\n",s,(unsigned long long)Y0,which);
  if(which&1){ cf_side(Y0); printf("CF-side done: runs=%llu steps=%llu\n",(unsigned long long)cf_runs,(unsigned long long)cf_steps); fflush(stdout);} 
  if(which&2){ a_side(Y0); printf("A-side done: (A,c) pairs=%llu\n",(unsigned long long)a_pairs); }
  printf("TOTAL FOUND lines=%llu\n",(unsigned long long)nfound); return 0; }
