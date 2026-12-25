// Local search for coverings of [1,n] by one residue class a_p mod p for each prime q<=p<=P.
// usage: ls688 n q P seed steps [restarts]
// prints best number of uncovered points; on success prints the assignment "p:a" (x == a mod p).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static uint64_t rs;
static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
int main(int argc,char**argv){
  int n=atoi(argv[1]), q=atoi(argv[2]), P=atoi(argv[3]); rs=strtoull(argv[4],0,10)*2654435761ULL+12345;
  long long steps=atoll(argv[5]); int restarts=argc>6?atoi(argv[6]):1;
  int pr[200],np=0;
  for(int p=q;p<=P;p++){int ok=p>1;for(int d=2;d*d<=p;d++)if(p%d==0){ok=0;break;} if(ok)pr[np++]=p;}
  int a[200],cnt[400],tabu[200]; int unc[400],pos[400],nu;
  int bestever=1<<30;
  for(int r=0;r<restarts;r++){
    memset(cnt,0,sizeof cnt);
    for(int i=0;i<np;i++){a[i]=rnd()%pr[i]; tabu[i]=0;}
    for(int i=0;i<np;i++) for(int x=1;x<=n;x++) if(x%pr[i]==a[i]) cnt[x]++;
    nu=0; for(int x=1;x<=n;x++){ if(cnt[x]==0){pos[x]=nu;unc[nu++]=x;} else pos[x]=-1; }
    int best=nu; int besta[200]; memcpy(besta,a,sizeof a);
    for(long long s=0;s<steps && nu>0;s++){
      int x=unc[rnd()%nu];
      int bi=-1,bd=-1000000,nt=0;
      int noise = (rnd()%1000)<30;
      if(noise){ bi=rnd()%np; }
      else for(int i=0;i<np;i++){
        int p=pr[i], b=x%p; if(b==a[i]) continue;
        if(tabu[i]>s) continue;
        int d=0;
        int st=b?b:p; for(int y=st;y<=n;y+=p) if(cnt[y]==0) d++;
        int sa=a[i]?a[i]:p; for(int y=sa;y<=n;y+=p) if(cnt[y]==1) d--;
        if(d>bd){bd=d;bi=i;nt=1;} else if(d==bd){ nt++; if(rnd()%nt==0) bi=i; }
      }
      if(bi<0) continue;
      int p=pr[bi], b=x%p;
      int sa=a[bi]?a[bi]:p;
      for(int y=sa;y<=n;y+=p){ cnt[y]--; if(cnt[y]==0){pos[y]=nu;unc[nu++]=y;} }
      a[bi]=b;
      int st=b?b:p;
      for(int y=st;y<=n;y+=p){ if(cnt[y]==0){ int k=pos[y]; unc[k]=unc[--nu]; pos[unc[k]]=k; pos[y]=-1; } cnt[y]++; }
      tabu[bi]=s+3+rnd()%5;
      if(nu<best){best=nu; memcpy(besta,a,sizeof a);}
    }
    if(best<bestever) bestever=best;
    if(best==0){
      printf("COVER n=%d q=%d P=%d :",n,q,P);
      for(int i=0;i<np;i++) printf(" %d:%d",pr[i],besta[i]); printf("\n");
      // self-check
      int bad=0; for(int x=1;x<=n;x++){int c=0;for(int i=0;i<np;i++) if(x%pr[i]==besta[i]) c=1; if(!c) bad++;}
      printf("selfcheck uncovered=%d\n",bad); fflush(stdout);
      return 0;
    }
  }
  printf("NOCOVERFOUND n=%d q=%d P=%d best_uncovered=%d\n",n,q,P,bestever);
  return 1;
}
