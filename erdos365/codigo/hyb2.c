// Second, separately written program for: all m <= M with m^2+1 powerful (m^2+1 = x^2 y^3).  M <= 10^19.
// Differences from hyb.c:
//  * "tower" side: candidates y = 1 mod 4 not divisible by any prime = 3 mod 4 below 2000 (no squarefree filter);
//    only the LEAST solution eps = p1+q1*sqrt(y) of p^2 - y q^2 = -1 is taken from the continued fraction; all solutions
//    are eps^k (k odd), and y | q_k  <=>  (y / gcd(y,q1)) | k ; eps^k is built by exact multiplication.
//  * Gaussian side: for A=a+bi and each d, the cubic in c (not in d) is solved; critical points c = d*b/a, c = -d*a/b.
// usage: hyb2 M Y0 which(1 tower, 2 gauss, 3 both)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128; typedef __int128 i128; typedef uint64_t u64; typedef int64_t i64;
static void show(u128 v){ char t[48]; int n=0; if(!v) t[n++]='0'; while(v){ t[n++]=(char)('0'+(int)(v%10)); v/=10; } while(n) putchar(t[--n]); }
static u128 rd(const char*s){ u128 v=0; int e=0; const char*q=s; while(*q&&*q!='e') v=v*10+(u128)(*q++-'0'); if(*q=='e') e=atoi(q+1); while(e-->0) v*=10; return v; }
static u64 root2(u128 n){ u64 lo=0, hi=((u64)1<<63); while(lo<hi){ u64 mid=lo+(hi-lo+1)/2; if((u128)mid*mid<=n) lo=mid; else hi=mid-1; } return lo; }
static u64 root3(u128 n){ u64 lo=0, hi=6900000000000ULL; while(lo<hi){ u64 mid=lo+(hi-lo+1)/2; if((u128)mid*mid*mid<=n) lo=mid; else hi=mid-1; } return lo; }
static u64 gcd64(u64 a,u64 b){ while(b){ u64 t=a%b; a=b; b=t; } return a; }
static u128 BIGM; static u64 hits=0;

static u64 nrun=0, nfund=0;
static void tower(u64 Y0){
  int sp[200], ns=0; for(int p=3;p<2000;p+=4){ int pr=1; for(int f=3;f*f<=p;f+=2) if(p%f==0){pr=0;break;} if(pr) sp[ns++]=p; }
  enum { BLK=1<<21 }; static unsigned char dead[BLK];
  for(u64 base=1; base<=Y0; base+=4ULL*BLK){           // slot i <-> y = base + 4 i  (y = 1 mod 4)
    memset(dead,0,BLK);
    for(int k=0;k<ns;k++){ u64 p=(u64)sp[k]; u64 i=0; while((base+4*i)%p) i++; for(;i<BLK;i+=p) dead[i]=1; }
    for(u64 i=0;i<BLK;i++){ if(dead[i]) continue; u64 y=base+4*i; if(y>Y0) break; if(y<5) continue;
      u64 r=root2(y); if(r*r==y) continue; nrun++;
      // continued fraction of sqrt(y): find first index with complete-quotient denominator 1
      u64 P=0,Q=1,a=r; u128 h0=1,h1=r,k0=0,k1=1; int odd=0, ok=0;
      for(;;){ P=a*Q-P; Q=(y-P*P)/Q; a=(r+P)/Q; odd^=1;
        if(Q==1){ ok=odd; break; }
        u128 h2=(u128)a*h1+h0; if(h2>BIGM) break; u128 k2=(u128)a*k1+k0; h0=h1; h1=h2; k0=k1; k1=k2; }
      if(!ok) continue;                         // even period, or least solution already > M
      nfund++; u128 p1=h1, q1=k1;               // p1^2 - y q1^2 = -1
      if(p1*p1+1 != (u128)y*q1*q1){ printf("BUG fundamental y=%llu\n",(unsigned long long)y); exit(1);} 
      u64 need=y/gcd64(y,(u64)(q1%y));          // exponents k with y | q_k are the multiples of need
      u128 Pk=p1,Qk=q1; u64 k=1;
      for(;;){ if((k&1) && k%need==0){ if(Qk%y){ printf("BUG tower\n"); exit(1);} printf("FOUND T m="); show(Pk); printf(" y=%llu x=",(unsigned long long)y); show(Qk/y); printf(" k=%llu\n",(unsigned long long)k); fflush(stdout); hits++; }
        // multiply by eps, stop as soon as the p-part exceeds M (it is increasing)
        if(Pk>BIGM/p1) break; u128 np=Pk*p1+(Qk*q1)*y; if(np>BIGM) break; u128 nq=Pk*q1+Qk*p1; Pk=np; Qk=nq; k++; }
    }
  }
}

static u64 ncase=0;
static i64 Uu,Vv; static i128 dd;
static i128 hval(i64 c){ i128 C=c; return (i128)Vv*C*C*C + 3*(i128)Uu*dd*C*C - 3*(i128)Vv*dd*dd*C - (i128)Uu*dd*dd*dd - 1; }
static void got(i64 a,i64 b,i64 c,i64 d){ i128 A=a,B=b,C=c,D=d;
  i128 r2=A*A-B*B,i2=2*A*B,r3=C*C*C-3*C*D*D,i3=3*C*C*D-D*D*D; i128 re=r2*r3-i2*i3, im=r2*i3+i2*r3;
  if(im!=1){ printf("BUG im\n"); exit(1);} if(re<0) re=-re; if(re==0||(u128)re>BIGM) return;
  u128 x=(u128)(A*A+B*B), y=(u128)(C*C+D*D); if((u128)re*(u128)re+1!=x*x*y*y*y){ printf("BUG norm\n"); exit(1);} 
  printf("FOUND G m="); show((u128)re); printf(" x="); show(x); printf(" y="); show(y); printf("  A=%lld%+lldi B=%lld%+lldi\n",(long long)a,(long long)b,(long long)c,(long long)d); fflush(stdout); hits++; }
static i64 flo(i128 n,i128 m){ if(m<0){ n=-n; m=-m; } i128 q=n/m; if(q*m>n) q--; return (i64)q; }
static void scan(i64 a,i64 b,i64 d,i64 lo,i64 hi){ // integer zeros of hval on [lo,hi], hval monotone there
  if(lo>hi) return; i128 vl=hval(lo), vh=hval(hi); if(vl==0) got(a,b,lo,d); if(hi!=lo && vh==0) got(a,b,hi,d);
  if((vl<0)==(vh<0) || vl==0 || vh==0) return;
  while(hi-lo>1){ i64 mid=lo+(hi-lo)/2; i128 vm=hval(mid); if(vm==0){ got(a,b,mid,d); return; } if((vm<0)==(vl<0)) lo=mid; else hi=mid; } }
static void gauss(u64 Y0){
  u128 lim=BIGM*BIGM+1; u64 X0=root2(lim/((u128)Y0*Y0*Y0)); printf("G-side: X0=%llu\n",(unsigned long long)X0);
  for(i64 b=0;(u64)(b*b)<=X0;b++) for(i64 a=1;(u64)(a*a+b*b)<=X0;a++){ if(a==b) continue;
    u64 x=(u64)(a*a+b*b); Uu=a*a-b*b; Vv=2*a*b; u64 Ymax=root3(lim/((u128)x*x)); i64 Dm=(i64)root2(Ymax);
    for(i64 d=-Dm;d<=Dm;d++){ ncase++; dd=d; i64 Cm=(i64)root2(Ymax-(u64)(d*d));
      if(b==0){ // V=0: U*d*(3c^2-d^2)=1
        if(a!=1||d==0) continue; i128 num=(i128)d*d*d+1; if(num%(3*(i128)d)) continue; i128 c2=num/(3*(i128)d); if(c2<0) continue; u64 c=root2((u128)c2);
        if((i128)c*c==c2 && (i64)c<=Cm){ got(a,b,(i64)c,d); if(c) got(a,b,-(i64)c,d); } continue; }
      i64 t1=flo((i128)d*b,a), t2=flo(-(i128)d*a,b); i64 s1=t1<t2?t1:t2, s2=t1<t2?t2:t1;
      // pieces: [-Cm, s1], [s1+1, s2], [s2+1, Cm]  (each clipped); the unit gaps around the critical points have no interior integer
      i64 e1=s1<Cm?s1:Cm; scan(a,b,d,-Cm,e1);
      i64 b2=s1+1>-Cm?s1+1:-Cm, e2=s2<Cm?s2:Cm; scan(a,b,d,b2,e2);
      i64 b3=s2+1>-Cm?s2+1:-Cm; scan(a,b,d,b3,Cm);
    } }
}
int main(int argc,char**argv){ if(argc<4) return 1; BIGM=rd(argv[1]); u64 Y0=(u64)rd(argv[2]); int w=atoi(argv[3]);
  printf("hyb2 M="); show(BIGM); printf(" Y0=%llu which=%d\n",(unsigned long long)Y0,w);
  if(w&1){ tower(Y0); printf("T-side done: candidates=%llu with_least_solution<=M=%llu\n",(unsigned long long)nrun,(unsigned long long)nfund); fflush(stdout); }
  if(w&2){ gauss(Y0); printf("G-side done: (A,d) cases=%llu\n",(unsigned long long)ncase); }
  printf("TOTAL FOUND lines=%llu\n",(unsigned long long)hits); return 0; }
