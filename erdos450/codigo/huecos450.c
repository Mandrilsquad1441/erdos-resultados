/* huecos450.c (Erdos #450) -- programa independiente de paseo450.c (otro metodo: huecos entre marcas).
   Marcados: enteros con un divisor d, n < d < 2n.  Periodo P = mcm(n+1..2n-1), H marcas por periodo.
   d_j = min_i (b_{i+j-1} - b_i) + 1 = menor numero de casillas consecutivas que contienen j marcas (i recorre un periodo).
   Para eps = a/b:  j es "mala" si existe y entero con d_j + 1 <= y y j > eps*y, o sea si  d_j + 1 <= ceil(b*j/a) - 1;
   la mayor y mala de ese j es ceil(b*j/a) - 1.   g_j = b*j - a*d_j es subaditiva y j mala => g_j > a.
   Si g_j <= 0 para todo j en [J0, 2*J0) (con 2*J0 - 1 <= J), entonces ningun j >= J0 es malo, y
   Y(eps,n) = max sobre j malas < J0 de ceil(b*j/a)   (0 si no hay).
   Uso: ./huecos450 n J  a1 b1 [a2 b2 ...]        Compilar: cc -O3 -o huecos450 huecos450.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long ull; typedef long long ll;
static ull gcd(ull a, ull b){ while(b){ ull t=a%b; a=b; b=t; } return a; }
#define SEG (1<<19)
int main(int argc,char**argv){
    if(argc<5){ fprintf(stderr,"uso: %s n J a b [a b ...]\n",argv[0]); return 2; }
    int n=atoi(argv[1]); int J=atoi(argv[2]);
    ull P=1; for(int d=n+1;d<=2*n-1;d++) P=P/gcd(P,d)*d;
    int32_t *B=malloc((size_t)(2*SEG+J+8)*sizeof(int32_t));   /* posiciones relativas a 'origen' */
    int32_t *mn=malloc((size_t)(J+2)*sizeof(int32_t)); for(int j=0;j<=J+1;j++) mn[j]=INT32_MAX;
    static unsigned char seg[SEG];
    ull origen=0; size_t nb=0;         /* B[0..nb) marcas pendientes (sus inicios aun no procesados del todo) */
    ull H=0, inicios=0; int fin_inicios=0;
    for(ull base=0; !fin_inicios; base+=SEG){
        memset(seg,0,SEG);
        for(int d=n+1;d<=2*n-1;d++){ ull st=((base+d-1)/d)*d; for(ull m=st;m<base+SEG;m+=d) seg[m-base]=1; }
        for(ull i=0;i<SEG;i++) if(seg[i]){ ull pos=base+i; if(pos<P) H++; B[nb++]=(int32_t)(pos-origen); }
        /* procesar los inicios i con i+J-1 < nb */
        if(nb>(size_t)J){
            size_t m=nb-J;                       /* inicios B[0..m) completos */
            /* solo cuentan los inicios con posicion < P */
            size_t mm=m; while(mm>0 && origen+(ull)B[mm-1]>=P) mm--;
            if(mm<m) fin_inicios=1;
            for(int j=1;j<=J;j++){ int32_t best=mn[j]; const int32_t *x=B, *y=B+j-1;
                for(size_t i=0;i<mm;i++){ int32_t dd=y[i]-x[i]; best = dd<best?dd:best; }
                mn[j]=best; }
            inicios+=mm;
            /* desplazar: quedan B[m..nb) y se cambia el origen */
            ull norig=origen+(ull)B[m]; int32_t sh=B[m];
            for(size_t i=m;i<nb;i++) B[i-m]=B[i]-sh;
            nb-=m; origen=norig;
        }
    }
    if(inicios!=H){ fprintf(stderr,"error: inicios=%llu H=%llu\n",inicios,H); return 3; }
    printf("n=%d P=%llu H=%llu J=%d\n",n,P,H,J);
    { char nom[64]; snprintf(nom,sizeof nom,"perfil_n%d.txt",n); FILE*fp=fopen(nom,"w");
      fprintf(fp,"# n=%d P=%llu H=%llu ; columnas: j d_j (menor numero de casillas consecutivas con j marcas)\n",n,P,H);
      for(int j=1;j<=J;j++) fprintf(fp,"%d %d\n",j,mn[j]+1); fclose(fp); }
    for(int k=3;k+1<argc;k+=2){ ll a=atoll(argv[k]), b=atoll(argv[k+1]);
        ll Y=0, jmal=0; int J0=-1;
        for(int j=1;j<=J;j++){ ll dj=(ll)mn[j]+1; ll ymax=(b*j+a-1)/a-1; if(dj+1<=ymax){ if(ymax+1>Y){Y=ymax+1;} jmal=j; } }
        for(int c=(int)jmal+1; 2*c-1<=J; c++){ int ok=1; for(int j=c;j<=2*c-1;j++){ if(b*j-a*((ll)mn[j]+1)>0){ok=0;break;} } if(ok){J0=c;break;} }
        printf("n=%d eps=%lld/%lld Y=%lld ultima_j_mala=%lld J0=%d %s\n",n,a,b,Y,jmal,J0,J0>0?"(cierre por subaditividad OK)":"(SIN CIERRE: aumentar J)");
    }
    return 0;
}
