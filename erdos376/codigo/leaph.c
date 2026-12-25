// Enumerador D (Erdos #376): "salto de rana" hibrido.
// x -> siguiente elemento de S_7, S_5, S_3 ... hasta punto fijo. Fase alta: enteros de NL*64 bits;
// fase baja: mientras los digitos altos (posiciones >= K_b) de x no cambian en ninguna base, se trabaja
// solo con las partes bajas x mod b^K_b en 128 bits.
// Uso: ./leaph E [fichero_lista]  Salida: por cada e=0..E:  e  A(10^e)  SHA-256 de la lista "n\n" (incluido 0) hasta 10^e
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <CommonCrypto/CommonDigest.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
#ifndef NL
#define NL 14
#endif
#define MAXD 760
typedef struct { u64 w[NL]; } big;
static const int BASE[3]={7,5,3}, CH[3]={22,27,40}, K[3]={42,51,75};
static u64 CHP[3]; static u128 PW[3][80];
static int cmpb(const big*a,const big*b){ for(int i=NL-1;i>=0;i--){ if(a->w[i]!=b->w[i]) return a->w[i]<b->w[i]?-1:1;} return 0; }
static u64 divsmall(big*a,u64 d){ u128 r=0; for(int i=NL-1;i>=0;i--){ u128 cur=(r<<64)|a->w[i]; a->w[i]=(u64)(cur/d); r=cur%d; } return (u64)r; }
static void mulsmalladd(big*a,u64 m,u64 c){ u128 carry=c; for(int i=0;i<NL;i++){ u128 cur=(u128)a->w[i]*m+carry; a->w[i]=(u64)cur; carry=cur>>64; } if(carry){fprintf(stderr,"overflow\n");exit(2);} }
static void addu(big*a,u128 v){ u128 c=(u128)a->w[0]+(u64)v; a->w[0]=(u64)c; c>>=64; c+=(u128)a->w[1]+(u64)(v>>64); a->w[1]=(u64)c; c>>=64; for(int i=2;i<NL&&c;i++){ c+=a->w[i]; a->w[i]=(u64)c; c>>=64; } if(c){fprintf(stderr,"overflow\n");exit(2);} }
static int iszero(const big*a){ for(int i=0;i<NL;i++) if(a->w[i]) return 0; return 1; }
static int todigits(big x,int bi,unsigned char*d){ int b=BASE[bi],n=0; while(!iszero(&x)){ u64 r=divsmall(&x,CHP[bi]); for(int k=0;k<CH[bi];k++){ d[n++]=r%b; r/=b; } } while(n>0&&d[n-1]==0) n--; return n; }
static void fromdigits(big*x,int bi,const unsigned char*d,int n){ int b=BASE[bi]; memset(x,0,sizeof *x); int top=((n+CH[bi]-1)/CH[bi])*CH[bi]; for(int s=top-CH[bi];s>=0;s-=CH[bi]){ u64 c=0; for(int k=CH[bi]-1;k>=0;k--){ int idx=s+k; c=c*b+(idx<n?d[idx]:0);} mulsmalladd(x,CHP[bi],c);} }
// menor y>=v con los K digitos en base b permitidos; si no existe por debajo de b^K devuelve b^K
static inline u128 next128(u128 v,int bi){ unsigned char d[80]; int n=0; const int Kb=K[bi];
  u64 lo,hi;
  if(bi==0){ const u64 C=3909821048582988049ULL; lo=(u64)(v%C); hi=(u64)(v/C); for(int k=0;k<22;k++){ d[n++]=lo%7; lo/=7; } for(int k=22;k<Kb;k++){ d[n++]=hi%7; hi/=7; }
    int i=Kb-1; while(i>=0&&d[i]<=3) i--; if(i<0) return v; int j=i+1; while(j<Kb&&d[j]>=3) j++; if(j>=Kb) return PW[bi][Kb]; return v-(v%PW[bi][j])+PW[bi][j]; }
  else if(bi==1){ const u64 C=7450580596923828125ULL; lo=(u64)(v%C); hi=(u64)(v/C); for(int k=0;k<27;k++){ d[n++]=lo%5; lo/=5; } for(int k=27;k<Kb;k++){ d[n++]=hi%5; hi/=5; }
    int i=Kb-1; while(i>=0&&d[i]<=2) i--; if(i<0) return v; int j=i+1; while(j<Kb&&d[j]>=2) j++; if(j>=Kb) return PW[bi][Kb]; return v-(v%PW[bi][j])+PW[bi][j]; }
  else { const u64 C=12157665459056928801ULL; lo=(u64)(v%C); hi=(u64)(v/C); for(int k=0;k<40;k++){ d[n++]=lo%3; lo/=3; } for(int k=40;k<Kb;k++){ d[n++]=hi%3; hi/=3; }
    int i=Kb-1; while(i>=0&&d[i]<=1) i--; if(i<0) return v; int j=i+1; while(j<Kb&&d[j]>=1) j++; if(j>=Kb) return PW[bi][Kb]; return v-(v%PW[bi][j])+PW[bi][j]; } }
static FILE *lst; static CC_SHA256_CTX ctx; static unsigned long long cnt_pos; static int cur_e;
static void snapshot(int e){ CC_SHA256_CTX c2=ctx; unsigned char md[32]; CC_SHA256_Final(md,&c2); printf("%d %llu ",e,cnt_pos); for(int i=0;i<32;i++) printf("%02x",md[i]); printf("\n"); fflush(stdout); }
static void emit(big x){ char s[400]; u64 parts[64]; int np=0,len; const u64 T=10000000000000000000ULL;
  if(iszero(&x)){ CC_SHA256_Update(&ctx,"0\n",2); if(lst) fputs("0\n",lst); return; }
  while(!iszero(&x)) parts[np++]=divsmall(&x,T);
  len=sprintf(s,"%llu",(unsigned long long)parts[np-1]); for(int i=np-2;i>=0;i--) len+=sprintf(s+len,"%019llu",(unsigned long long)parts[i]);
  int e=len; if(s[0]=='1'){ int z=1; for(int i=1;i<len;i++) if(s[i]!='0'){z=0;break;} if(z) e=len-1; }
  while(cur_e<e){ snapshot(cur_e); cur_e++; }
  s[len++]='\n'; s[len]=0; CC_SHA256_Update(&ctx,s,len); cnt_pos++; if(lst) fputs(s,lst); }
int main(int argc,char**argv){ int E=atoi(argv[1]); lst=argc>2?fopen(argv[2],"w"):NULL;
  for(int i=0;i<3;i++){ CHP[i]=1; for(int k=0;k<CH[i];k++) CHP[i]*=BASE[i]; PW[i][0]=1; for(int k=1;k<=K[i];k++) PW[i][k]=PW[i][k-1]*BASE[i]; }
  if(CHP[0]!=3909821048582988049ULL||CHP[1]!=7450580596923828125ULL||CHP[2]!=12157665459056928801ULL){fprintf(stderr,"const\n");return 2;}
  big X; memset(&X,0,sizeof X); X.w[0]=1; for(int i=0;i<E;i++) mulsmalladd(&X,10,0);
  if(X.w[NL-1]>>56){fprintf(stderr,"E too large for NL\n");return 2;}
  big x; memset(&x,0,sizeof x); unsigned long long frames=0,hi_steps=0,lo_calls=0; CC_SHA256_Init(&ctx); cur_e=0;
  static unsigned char d[3][MAXD+2];
  while(cmpb(&x,&X)<=0){
    // fase alta: digitos en posiciones >= K_b deben ser validos en las tres bases
    u128 low[3],rem[3]; int ok=1;
    for(int bi=0;bi<3&&ok;bi++){ int b=BASE[bi],m=(b-1)/2; int n=todigits(x,bi,d[bi]); if(n>MAXD-2){fprintf(stderr,"MAXD\n");return 2;}
      int i=n-1; while(i>=K[bi]&&d[bi][i]<=m) i--;
      if(i>=K[bi]){ int j=i+1; while(j<n&&d[bi][j]>=m) j++; if(j>=n){ d[bi][j]=1; n=j+1; } else d[bi][j]++; for(int k=0;k<j;k++) d[bi][k]=0; fromdigits(&x,bi,d[bi],n); hi_steps++; ok=0; break; }
      u128 v=0; for(int k=K[bi]-1;k>=0;k--) v=v*b+(k<n?d[bi][k]:0); low[bi]=v; rem[bi]=PW[bi][K[bi]]-v; }
    if(!ok) continue;
    frames++;
    u128 F=rem[0]; if(rem[1]<F) F=rem[1]; if(rem[2]<F) F=rem[2];
    u128 t=0; int stable=0,bi=0,stop=0;
    while(t<F){ u128 v=low[bi]+t, y=next128(v,bi); lo_calls++;
      if(y!=v){ if(y>=PW[bi][K[bi]]){ t=rem[bi]; break; } t+=y-v; stable=1; }
      else if(++stable==3){ big n=x; addu(&n,t); if(cmpb(&n,&X)>0){ stop=1; break; } emit(n); t+=1; stable=0; }
      bi=(bi+1)%3; }
    if(stop) break;
    addu(&x,t); }
  while(cur_e<=E){ snapshot(cur_e); cur_e++; }
  fprintf(stderr,"E=%d A=%llu marcos=%llu pasos_altos=%llu llamadas_bajas=%llu\n",E,cnt_pos,frames,hi_steps,lo_calls); if(lst) fclose(lst); return 0; }
