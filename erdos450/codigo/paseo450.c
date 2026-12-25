/* paseo450.c  (Erdos #450)  Umbral exacto Y(eps,n) para eps = a/b, en la lectura de Formal Conjectures / Henriksson:
   un entero m esta "marcado" si tiene un divisor d con n < d < 2n; la ventana abierta (x, x+y), x,y enteros,
   tiene y-1 casillas; y es "mala" si alguna x da  #marcados > eps*y.  Y = 1 + (ultima y mala), 0 si ninguna.
   Reduccion (cuerpo_envio.md, lema 1): Y = Lmax + 2, con Lmax = longitud maxima de un bloque de enteros
   consecutivos con  suma de (b*[marcado] - a) >= a+1.
   Metodo: paseo S_t = sum_{m<=t} (b*[m marcado] - a) sobre 3 periodos P = mcm(n+1..2n-1); para cada nivel v se
   guarda tau(v) = primer instante con S <= v; en cada t el candidato es t - tau(S_t - a - 1).
   Solo se aceptan candidatos con tau en el 2.o periodo o despues (primeros pasos exactos).  Se informa tambien
   G = max_t (S_t - min_{u<t} S_u) y la caida por periodo D: si G < a+1+D no hay bloques validos mas largos que P.
   Uso: ./paseo450 n a b        Compilar: cc -O2 -o paseo450 paseo450.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef long long ll; typedef unsigned long long ull;
static ull gcd(ull a, ull b){ while(b){ ull t=a%b; a=b; b=t; } return a; }
#define SEG (1<<20)
#define NB (1<<24)                      /* niveles guardados (circular) */
int main(int argc,char**argv){
    if(argc<4){ fprintf(stderr,"uso: %s n a b\n",argv[0]); return 2; }
    int n=atoi(argv[1]); ll a=atoll(argv[2]), b=atoll(argv[3]);
    ull P=1; for(int d=n+1;d<=2*n-1;d++) P=P/gcd(P,d)*d;
    ull T=3*P; if(T<3000) T=(3000/P+1)*P;        /* al menos 3 periodos */
    ull nper=T/P;
    static unsigned char seg[SEG];
    ll *tau=malloc((size_t)NB*sizeof(ll));
    ll S=0, runmin=0; tau[0]=0;                  /* S_0 = 0 en t=0; nivel v -> indice (-v) mod NB */
    ull marcas=0; ll G=0; ll best=0, bu=0, bt=0; ll marcas_periodo=0;
    for(ull base=1; base<=T; base+=SEG){
        ull fin=base+SEG-1; if(fin>T) fin=T; ull len=fin-base+1;
        memset(seg,0,len);
        for(int d=n+1;d<=2*n-1;d++){ ull st=((base+d-1)/d)*d; for(ull m=st;m<=fin;m+=d) seg[m-base]=1; }
        for(ull i=0;i<len;i++){ ll t=(ll)(base+i);
            if(seg[i]){ S+=b-a; if((ull)t<=P) marcas_periodo++; }
            else { S-=a; }
            if(S<runmin){ for(ll v=runmin-1;v>=S;v--) tau[(ull)(-v)&(NB-1)]=t; runmin=S; }
            ll dd=S-runmin; if(dd>G){ G=dd; if(G>=NB-2*b){ fprintf(stderr,"desbordamiento de niveles\n"); return 3; } }
            ll v=S-(a+1);
            if(v>=runmin){ ll u=tau[(ull)(-v)&(NB-1)]; if((ull)u>=P && t-u>best){ best=t-u; bu=u; bt=t; } }
        }
    }
    ll D=(ll)a*(ll)P-(ll)b*marcas_periodo;       /* caida por periodo */
    /* comprobacion directa del testigo: bloque u+1..t */
    ll k=0; for(ll m=bu+1;m<=bt;m++){ int mk=0; for(int d=n+1;d<=2*n-1;d++) if(m%d==0){mk=1;break;} k+=mk; }
    ll Y = best? best+2 : 0;
    printf("n=%d eps=%lld/%lld P=%llu marcas_por_periodo=%lld densidad=%.6f D=%lld G=%lld  Lmax=%lld Y=%lld  testigo: x=%lld y=%lld marcados=%lld (%s)  cota_larga:%s periodos=%llu\n",
        n,a,b,P,marcas_periodo,(double)marcas_periodo/P,D,G,best,Y,bu%(ll)P,best+1,k,
        (best==0 || b*k>a*(best+1))?"k>eps*y OK":"FALLO", (D>0 && G<a+1+D)?"OK":"NO", nper);
    return 0;
}
