// Segundo verificador, escrito aparte (no comparte codigo con el buscador ni con el de Python).
// Calcula cada suma directamente desde su mascara en __int128, ordena indices con qsort,
// exige sumas estrictamente crecientes y cuenta pares consecutivos con mascaras disjuntas.
// Ademas comprueba la identidad de simetria: el conteo = 1 + (pares disjuntos estrictamente bajo la mitad).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef __int128 I;
static I *sum;
static int cmp(const void*a,const void*b){ unsigned x=*(const unsigned*)a,y=*(const unsigned*)b; return (sum[x]>sum[y])-(sum[x]<sum[y]); }
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); char line[8192]; int allok=1;
  while(fgets(line,sizeof line,f)){
    if(line[0]=='#'||line[0]=='\n') continue;
    char*p=strchr(line,':'); if(!p) continue; *p=0; int k,val; sscanf(line,"%d %d",&k,&val);
    long long w[64]; int m=0; char*tok=strtok(p+1," \t\n"); while(tok){ w[m++]=atoll(tok); tok=strtok(0," \t\n"); }
    int ok=(m==k); for(int i=0;i<m;i++) if(w[i]<=0) ok=0;
    unsigned N=1u<<k; sum=malloc(sizeof(I)*N); unsigned*idx=malloc(sizeof(unsigned)*N);
    I tot=0; for(int i=0;i<k;i++) tot+=w[i];
    for(unsigned s=0;s<N;s++){ I t=0; for(int i=0;i<k;i++) if(s&(1u<<i)) t+=w[i]; sum[s]=t; idx[s]=s; }
    qsort(idx,N,sizeof(unsigned),cmp);
    long cnt=0,below=0; int strict=1;
    for(unsigned j=0;j+1<N;j++){ unsigned a=idx[j],b=idx[j+1];
      if(!(sum[a]<sum[b])) strict=0;
      if((a&b)==0){ cnt++; if(2*sum[b]<tot) below++; } }
    // el par central une complementarios
    unsigned ca=idx[N/2-1],cb=idx[N/2]; int mid=((ca^cb)==N-1);
    ok = ok && strict && cnt==val && mid && cnt==below+1;
    allok&=ok;
    printf("k=%d declarado=%d contado=%ld distintas=%d central_complementario=%d bajo_mitad+1=%ld %s\n",k,val,cnt,strict,mid,below+1,ok?"OK":"FALLO");
    free(sum);free(idx);
  }
  printf(allok?"PASS\n":"FAIL\n"); return !allok;
}
