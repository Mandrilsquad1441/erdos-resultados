/* cadena445.c  (Erdos #445)
   Para cada primo impar p en [lo,hi] certifica que TODO bloque de W enteros consecutivos
   contiene a,b con ab = 1 (mod p), donde W = floor(p^c) - 1 (conservador: el intervalo abierto
   (n, n+p^c) contiene al menos ceil(p^c)-1 >= floor(p^c) >= W+1 enteros consecutivos... se usa W).
   Metodo: cadena de pares (s_i,e_i), s_i<=e_i, s_i*e_i=1 (mod p), 1=s_0<s_1<...<s_k=p-1,
   con e_{i+1} <= s_i + W.  (Lema de la cadena en cuerpo_envio.md.)
   Primos pequenos (p < PEQ) o en los que la busqueda voraz falla: m(p) exacto en O(p).
   Uso: ./cadena445 c_num c_den lo hi [modo]
        modo 0 (defecto): resumen;  modo 1: imprime la cadena de cada primo (certificado);
        modo 2: imprime "p m(p)" exacto para cada primo;
        modo 3: prueba de solidez: usa W = m(p)-1 (debe FALLAR siempre la cadena).
   Compilar: cc -O2 -o cadena445 cadena445.c -lm                                              */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef uint64_t u64; typedef int64_t i64;
#define PEQ 20000
#define LOTE 32

static u64 inv_euclides(u64 a, u64 p){           /* inverso de a mod p, 0<a<p */
    i64 r0=(i64)p, r1=(i64)a, t0=0, t1=1;
    while(r1){ i64 q=r0/r1, r2=r0-q*r1, t2=t0-q*t1; r0=r1; r1=r2; t0=t1; t1=t2; }
    if(t0<0) t0+=(i64)p;
    return (u64)t0;
}

/* m(p) exacto: menor L tal que todo bloque de L residuos ciclicos consecutivos contiene un par.
   E(u) = u + ((inv(u) - u) mod p) para u en 1..p-1 (arco orientado u -> inv u), en la recta doblada. */
static u64 m_exacto(u64 p){
    u64 *inv=malloc(p*sizeof(u64)); u64 *E=malloc(2*p*sizeof(u64));
    inv[1]=1; for(u64 i=2;i<p;i++) inv[i]=(p-(p/i)*inv[p%i]%p)%p;
    for(u64 u=0;u<2*p;u++){ u64 r=u%p; if(r==0){E[u]=UINT64_MAX; continue;}
        u64 d=(inv[r]+p-r)%p; E[u]=u+d; }
    u64 best=0, suf=UINT64_MAX;
    /* sufijo minimo: para t en [0,p) g(t)=min_{u>=t, u<t+p} E(u); como E(u+p)=E(u)+p, basta min_{u>=t} sobre [t,2p) */
    for(i64 u=2*(i64)p-1;u>=0;u--){ if(E[u]<suf) suf=E[u]; if((u64)u<p){ u64 L=suf-(u64)u+1; if(L>best) best=L; } }
    free(inv); free(E); return best;
}

static u64 *cad_s,*cad_e; static int cad_n;
/* devuelve 1 si construye la cadena para (p,W); 0 si la busqueda voraz falla. nc = n. de candidatos probados */
static int cadena(u64 p, u64 W, u64 *nc, int guarda){
    u64 S=W/4, s=1; u64 x[LOTE], pre[LOTE], iv[LOTE];
    cad_n=0; if(guarda){cad_s[0]=1;cad_e[0]=1;cad_n=1;}
    if(W<2) return 0;
    for(;;){
        u64 T=s+W;
        if(T>=p-1){ if(guarda){cad_s[cad_n]=p-1;cad_e[cad_n]=p-1;cad_n++;} return 1; }
        u64 xc=T-S, xmin=s+S+1; int hecho=0;
        while(!hecho && xc>=xmin){
            int k=0; u64 acc=1;
            while(k<LOTE && xc>=xmin){ x[k]=xc; pre[k]=acc; acc=acc*xc%p; k++; xc--; }
            u64 ia=inv_euclides(acc,p);
            for(int j=k-1;j>=0;j--){ iv[j]=ia*pre[j]%p; ia=ia*x[j]%p; }
            *nc+=k;
            for(int j=0;j<k;j++){
                u64 a=x[j], b=iv[j], lo_=a<b?a:b, hi_=a<b?b:a;
                if(hi_-lo_<=S){ /* par (lo_,hi_): lo_>=a-S>s, hi_<=a+S<=T */
                    if(a*b%p!=1){ fprintf(stderr,"ERROR interno: inverso incorrecto p=%llu\n",(unsigned long long)p); exit(3); }   /* comprobacion directa del par */
                    s=lo_; if(guarda){cad_s[cad_n]=lo_;cad_e[cad_n]=hi_;cad_n++;} hecho=1; break; }
            }
        }
        if(!hecho) return 0;
    }
}

int main(int argc,char**argv){
    if(argc<5){fprintf(stderr,"uso: %s c_num c_den lo hi [modo]\n",argv[0]);return 2;}
    double c=atof(argv[1])/atof(argv[2]); u64 lo=strtoull(argv[3],0,10), hi=strtoull(argv[4],0,10);
    int modo=argc>5?atoi(argv[5]):0;
    if(lo<3) lo=3; if(!(lo&1)) lo++;
    u64 n=(hi>=lo)?(hi-lo)/2+1:0;               /* impares lo, lo+2, ... */
    unsigned char *comp=calloc(n+1,1);
    for(u64 q=3;q*q<=hi;q+=2){                   /* criba (q compuesto tambien: inofensivo) */
        u64 st=q*q; if(st<lo){ st=((lo+q-1)/q)*q; } if(!(st&1)) st+=q;
        for(u64 m=st;m<=hi;m+=2*q) comp[(m-lo)/2]=1;
    }
    cad_s=malloc((1<<20)*sizeof(u64)); cad_e=malloc((1<<20)*sizeof(u64));
    u64 np=0,ncad=0,nex=0,nfallo_voraz=0,nmal=0,cand=0,maxk=0; double maxrat=0; u64 pmax=0;
    for(u64 i=0;i<n;i++){ if(comp[i]) continue; u64 p=lo+2*i; np++;
        u64 W=(u64)floor(pow((double)p,c)); if(W>=1) W-=1;
        if(modo==2){ printf("%llu %llu\n",(unsigned long long)p,(unsigned long long)m_exacto(p)); continue; }
        if(modo==3){ u64 m=m_exacto(p); u64 nc=0; int ok=(m>=3)?cadena(p,m-1,&nc,0):0; if(ok){nmal++; printf("SOLIDEZ ROTA p=%llu\n",(unsigned long long)p);} continue; }
        int ok=0; u64 nc=0;
        if(p>=PEQ){ ok=cadena(p,W,&nc,modo==1); cand+=nc; if(!ok) nfallo_voraz++; }
        if(ok){ ncad++; if(modo==1){ printf("p=%llu W=%llu k=%d:",(unsigned long long)p,(unsigned long long)W,cad_n);
                    for(int j=0;j<cad_n;j++) printf(" %llu,%llu",(unsigned long long)cad_s[j],(unsigned long long)cad_e[j]); printf("\n"); } }
        else { u64 m=m_exacto(p); nex++; double r=log((double)m)/log((double)p); if(r>maxrat){maxrat=r;pmax=p;}
               double Hd=pow((double)p,c); u64 Wex=(u64)floor(Hd);   /* (n,n+H) contiene >= floor(H) enteros si H no es entero */
               if(Hd-floor(Hd)<1e-6||ceil(Hd)-Hd<1e-6){ printf("AVISO redondeo p=%llu\n",(unsigned long long)p); Wex-=1; }
               if(m>Wex){ nmal++; printf("NO CERTIFICADO p=%llu m=%llu W=%llu\n",(unsigned long long)p,(unsigned long long)m,(unsigned long long)W); } }
    }
    if(modo==0||modo==3) printf("c=%s/%s lo=%llu hi=%llu primos=%llu cadena=%llu exactos=%llu (fallos_voraz=%llu) no_certificados=%llu candidatos=%llu max_log_m/log_p(exactos)=%.6f en p=%llu\n",
        argv[1],argv[2],(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)np,(unsigned long long)ncad,(unsigned long long)nex,
        (unsigned long long)nfallo_voraz,(unsigned long long)nmal,(unsigned long long)cand,maxrat,(unsigned long long)pmax);
    return nmal?1:0;
}
