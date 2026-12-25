/* raices445.c  (Erdos #445) -- segundo programa, escrito aparte y con otro metodo.
   Para cada primo impar p en [lo,hi] y W = floor(p^c) - 1 busca pares de residuos (x, x+d) con
   x(x+d) = 1 (mod p) resolviendo la cuadratica x^2 + d x - 1 = 0, d = 1,2,3,...  (x = (-d +- sqrt(d^2+4))/2),
   y comprueba que los pares hallados (mas (1,1) y (p-1,p-1)) cumplen la condicion de cobertura:
      para cada par i (ordenados por inicio s_i), min{ e_j : s_j > s_i } <= s_i + W.
   Cada par se comprueba con una multiplicacion directa antes de aceptarlo.
   Uso: ./raices445 c_num c_den lo hi [Wmenos]   (Wmenos=1: prueba de solidez, lee "p m" de stdin y usa W=m-1)
   Compilar: cc -O2 -o raices445 raices445.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
typedef unsigned long long ull;
static ull P;
static inline ull mm(ull a, ull b){ return a*b%P; }
static ull pw(ull a, ull e){ ull r=1; while(e){ if(e&1) r=mm(r,a); a=mm(a,a); e>>=1; } return r; }
static ull Q; static int EE; static ull ZZ;            /* P-1 = Q*2^EE, ZZ = z^Q con z no residuo */
static void prepara(void){ Q=P-1; EE=0; while(!(Q&1)){Q>>=1;EE++;} ull z=2; while(pw(z,(P-1)/2)!=P-1) z++; ZZ=pw(z,Q); }
/* raiz cuadrada mod P (Tonelli-Shanks). Devuelve 1 y *r si a es residuo (a!=0). */
static int raiz(ull a, ull *r){
    ull t=pw(a,(Q-1)/2), x=mm(a,t), b=mm(x,t), g=ZZ; int e=EE;
    while(b!=1){ int m=0; ull bb=b; while(bb!=1){ bb=mm(bb,bb); m++; if(m==e) return 0; }
        ull gs=g; for(int i=0;i<e-m-1;i++) gs=mm(gs,gs);
        x=mm(x,gs); g=mm(gs,gs); b=mm(b,g); e=m; }
    *r=x; return 1;
}
#define MAXN 200000
static ull S[MAXN],E[MAXN]; static int n;
static void inserta(ull s, ull e){ int i=n; while(i>0 && S[i-1]>s){S[i]=S[i-1];E[i]=E[i-1];i--;} S[i]=s;E[i]=e;n++; }
static int cubierto(ull W){            /* S ordenado ascendente, S[0]=1, S[n-1]=P-1 */
    ull mine=E[n-1];
    for(int i=n-2;i>=0;i--){ if(S[i]==S[i+1]) { if(E[i]<mine) mine=E[i]; continue; }
        if(mine> S[i]+W) return 0; if(E[i]<mine) mine=E[i]; }
    return 1;
}
static int certifica(ull p, ull W, ull *usados){
    P=p; if(W<2) return 0; prepara(); n=0; inserta(1,1); inserta(p-1,p-1);
    ull inv2=(p+1)/2; int pend=0; ull umbral=p/W;
    for(ull d=1; d<=W/2 && n<MAXN-4; d++){
        ull D=(d%p)*(d%p)%p; D=(D+4)%p; ull r; int k=0; ull xs[2];
        if(D==0){ xs[k++]=mm((p-d%p)%p,inv2); }
        else if(raiz(D,&r)){ xs[k++]=mm((2*p-d%p+r)%p,inv2); xs[k++]=mm((3*p-d%p-r)%p,inv2); }
        for(int j=0;j<k;j++){ ull x=xs[j]; if(x==0||x+d>p-1) continue;      /* sin vuelta: 1<=x<x+d<=p-1 */
            if(x*(x+d)%p!=1){ fprintf(stderr,"ERROR interno raiz p=%llu d=%llu\n",p,d); exit(3); }
            inserta(x,x+d); pend++; }
        if((ull)n>=umbral && pend>=8){ pend=0; if(cubierto(W)){ *usados+=d; return 1; } }
    }
    return cubierto(W);
}
int main(int argc,char**argv){
    if(argc<5){fprintf(stderr,"uso\n");return 2;}
    double c=atof(argv[1])/atof(argv[2]); ull lo=strtoull(argv[3],0,10), hi=strtoull(argv[4],0,10);
    int solidez=argc>5?atoi(argv[5]):0;
    if(solidez){ ull p,m,tot=0,mal=0; while(scanf("%llu %llu",&p,&m)==2){ if(p<lo||p>hi||m<4) continue; ull u=0; tot++;
            if(certifica(p,m-1,&u)){mal++;printf("SOLIDEZ ROTA p=%llu\n",p);} }
        printf("solidez: %llu primos probados con W=m(p)-1, certificados (deberia ser 0): %llu\n",tot,mal); return mal?1:0; }
    if(lo<3) lo=3; if(!(lo&1)) lo++;
    ull nn=(hi>=lo)?(hi-lo)/2+1:0; unsigned char *comp=calloc(nn+1,1);
    for(ull q=3;q*q<=hi;q+=2){ ull st=q*q; if(st<lo) st=((lo+q-1)/q)*q; if(!(st&1)) st+=q; for(ull m=st;m<=hi;m+=2*q) comp[(m-lo)/2]=1; }
    ull np=0,ok=0,usados=0,nfallo=0;
    for(ull i=0;i<nn;i++){ if(comp[i]) continue; ull p=lo+2*i; np++;
        ull W=(ull)floorl(powl((long double)p,(long double)c)); if(W>=1) W-=1;
        if(certifica(p,W,&usados)) ok++; else { nfallo++; if(nfallo<=3000) printf("SIN CERTIFICAR p=%llu W=%llu\n",p,W); } }
    printf("c=%s/%s lo=%llu hi=%llu primos=%llu certificados=%llu sin_certificar=%llu suma_d=%llu\n",argv[1],argv[2],lo,hi,np,ok,nfallo,usados);
    return 0;
}
