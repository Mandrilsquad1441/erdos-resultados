// Enumerador C (Erdos #376): arbol de cilindros en bases 3, 5, 7, hibrido:
// parte alta con enteros de NL*64 bits, parte baja (cilindros < 2^119) con enteros de 128 bits.
// Lista en orden creciente todos los n en [0,10^E] con digitos <=1 (base 3), <=2 (base 5), <=3 (base 7).
// Uso: ./cylh E [fichero_lista]   Salida: por cada e=0..E:  e  A(10^e)  SHA-256 de la lista "n\n" (incluido 0) hasta 10^e
// A(X) = #{1 <= n <= X}.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <CommonCrypto/CommonDigest.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
#ifndef NL
#define NL 14
#endif
#define MAXK 760
typedef struct { u64 w[NL]; } big;
static const int B[3]={3,5,7}, M[3]={1,2,3}, KT[3]={75,51,42};
static big P[3][MAXK]; static int KMAX[3]; static u128 p[3][80];
static big X, Xp1; static int E;
static FILE *lst; static CC_SHA256_CTX ctx; static unsigned long long cnt_pos, nodes_top, nodes_bot; static int cur_e;
static inline int cmpb(const big*a,const big*b){ for(int i=NL-1;i>=0;i--) if(a->w[i]!=b->w[i]) return a->w[i]<b->w[i]?-1:1; return 0; }
static inline void addb(big*r,const big*a,const big*b){ u128 c=0; for(int i=0;i<NL;i++){ c+=(u128)a->w[i]+b->w[i]; r->w[i]=(u64)c; c>>=64; } if(c){fprintf(stderr,"overflow add\n");exit(2);} }
static inline void addu(big*r,const big*a,u128 v){ u128 c=(u128)a->w[0]+(u64)v; r->w[0]=(u64)c; c>>=64; c+=(u128)a->w[1]+(u64)(v>>64); r->w[1]=(u64)c; c>>=64; for(int i=2;i<NL;i++){ c+=a->w[i]; r->w[i]=(u64)c; c>>=64; } }
// a-b (a>=b); devuelve min(a-b, 2^126)
static u128 subcap(const big*a,const big*b){ big r; u64 br=0; for(int i=0;i<NL;i++){ u64 x=a->w[i], y=b->w[i]; u64 d=x-y; u64 b1=x<y; u64 d2=d-br; u64 b2=d<br; r.w[i]=d2; br=b1|b2; } if(br){fprintf(stderr,"negative sub\n");exit(2);} int big_=0; for(int i=2;i<NL;i++) if(r.w[i]) big_=1; u128 v=((u128)r.w[1]<<64)|r.w[0]; u128 cap=(u128)1<<126; if(big_||v>cap) return cap; return v; }
static u64 divsmall(big*a,u64 d){ u128 r=0; for(int i=NL-1;i>=0;i--){ u128 cur=(r<<64)|a->w[i]; a->w[i]=(u64)(cur/d); r=cur%d; } return (u64)r; }
static int iszero(const big*a){ for(int i=0;i<NL;i++) if(a->w[i]) return 0; return 1; }
static void snapshot(int e){ CC_SHA256_CTX c2=ctx; unsigned char md[32]; CC_SHA256_Final(md,&c2); printf("%d %llu ",e,cnt_pos); for(int i=0;i<32;i++) printf("%02x",md[i]); printf("\n"); fflush(stdout); }
static void emit(const big*n){ char s[400]; u64 parts[64]; int np=0; big x=*n; const u64 T=10000000000000000000ULL; int len;
  if(iszero(&x)){ strcpy(s,"0\n"); len=2; CC_SHA256_Update(&ctx,s,len); if(lst) fputs(s,lst); return; }
  while(!iszero(&x)) parts[np++]=divsmall(&x,T);
  len=sprintf(s,"%llu",(unsigned long long)parts[np-1]); for(int i=np-2;i>=0;i--) len+=sprintf(s+len,"%019llu",(unsigned long long)parts[i]);
  int pw=(s[0]=='1'); for(int i=1;i<len&&pw;i++) if(s[i]!='0') pw=0;
  int e=pw?len-1:len;                 // menor e con n<=10^e
  while(cur_e<e){ snapshot(cur_e); cur_e++; }
  s[len++]='\n'; s[len]=0; CC_SHA256_Update(&ctx,s,len); cnt_pos++; if(lst) fputs(s,lst); }
static big O; static u128 hiX;
static void bot(u128 o0,u128 o1,u128 o2,int k0,int k1,int k2){
  nodes_bot++;
  if(!(k0|k1|k2)){ if(o0!=o1||o0!=o2){fprintf(stderr,"leaf mismatch\n");exit(2);} big n; addu(&n,&O,o0); emit(&n); return; }
  u128 s0=p[0][k0], s1=p[1][k1], s2=p[2][k2];
  if(s0>=s1&&s0>=s2){ u128 lo=o1>o2?o1:o2, hi=o1+s1; if(o2+s2<hi) hi=o2+s2; if(hiX<hi) hi=hiX; u128 q=p[0][k0-1], a=o0;
    for(int d=0;d<=1;d++){ if(a<hi&&a+q>lo) bot(a,o1,o2,k0-1,k1,k2); a+=q; } }
  else if(s1>=s2){ u128 lo=o0>o2?o0:o2, hi=o0+s0; if(o2+s2<hi) hi=o2+s2; if(hiX<hi) hi=hiX; u128 q=p[1][k1-1], a=o1;
    for(int d=0;d<=2;d++){ if(a<hi&&a+q>lo) bot(o0,a,o2,k0,k1-1,k2); a+=q; } }
  else { u128 lo=o0>o1?o0:o1, hi=o0+s0; if(o1+s1<hi) hi=o1+s1; if(hiX<hi) hi=hiX; u128 q=p[2][k2-1], a=o2;
    for(int d=0;d<=3;d++){ if(a<hi&&a+q>lo) bot(o0,o1,a,k0,k1,k2-1); a+=q; } } }
static void top(const big*l,const int*k){
  nodes_top++;
  if(k[0]<=KT[0]&&k[1]<=KT[1]&&k[2]<=KT[2]){
    O=l[0]; if(cmpb(&l[1],&O)<0) O=l[1]; if(cmpb(&l[2],&O)<0) O=l[2];
    if(cmpb(&O,&X)>0) return;
    u128 o[3]; for(int j=0;j<3;j++){ o[j]=subcap(&l[j],&O); if(o[j]>=((u128)1<<122)){fprintf(stderr,"offset too large\n");exit(2);} }
    hiX=subcap(&X,&O)+1; bot(o[0],o[1],o[2],k[0],k[1],k[2]); return; }
  int i=-1; for(int j=0;j<3;j++) if(k[j]>KT[j] && (i<0||cmpb(&P[j][k[j]],&P[i][k[i]])>0)) i=j;
  big lo,hi=Xp1; memset(&lo,0,sizeof lo);
  for(int j=0;j<3;j++) if(j!=i){ if(cmpb(&l[j],&lo)>0) lo=l[j]; big h; addb(&h,&l[j],&P[j][k[j]]); if(cmpb(&h,&hi)<0) hi=h; }
  big a=l[i]; const big*q=&P[i][k[i]-1];
  for(int d=0;d<=M[i];d++){ big ae; addb(&ae,&a,q);
    if(cmpb(&a,&hi)<0&&cmpb(&ae,&lo)>0){ big nl[3]={l[0],l[1],l[2]}; int nk[3]={k[0],k[1],k[2]}; nl[i]=a; nk[i]--; top(nl,nk); }
    a=ae; } }
int main(int argc,char**argv){ E=atoi(argv[1]); lst=argc>2?fopen(argv[2],"w"):NULL;
  memset(&X,0,sizeof X); X.w[0]=1; for(int i=0;i<E;i++){ u128 c=0; for(int j=0;j<NL;j++){ c+=(u128)X.w[j]*10; X.w[j]=(u64)c; c>>=64; } if(c){fprintf(stderr,"E too large\n");return 2;} }
  if(X.w[NL-1]>>56){fprintf(stderr,"E too large for NL\n");return 2;}
  big one; memset(&one,0,sizeof one); one.w[0]=1; addb(&Xp1,&X,&one);
  int k0[3]; big l0[3]; memset(l0,0,sizeof l0);
  for(int j=0;j<3;j++){ P[j][0]=one; int k=0; while(cmpb(&P[j][k],&X)<=0){ big t; memset(&t,0,sizeof t); for(int d=0;d<B[j];d++) addb(&t,&t,&P[j][k]); k++; P[j][k]=t; if(k>=MAXK-1){fprintf(stderr,"MAXK\n");return 2;} } k0[j]=k;
    p[j][0]=1; for(int q=1;q<=KT[j];q++) p[j][q]=p[j][q-1]*B[j]; }
  CC_SHA256_Init(&ctx); cur_e=0; top(l0,k0);
  while(cur_e<=E){ snapshot(cur_e); cur_e++; }
  fprintf(stderr,"E=%d A=%llu nodos_alto=%llu nodos_bajo=%llu\n",E,cnt_pos,nodes_top,nodes_bot); if(lst) fclose(lst); return 0; }
