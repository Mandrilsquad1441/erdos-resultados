/* brute663.c -- literal brute force for Erdos #663: for n = 1..N compute
 * q(n,k) = least prime p such that no (n+i), 1<=i<=k, is divisible by p
 * directly from the definition (trial division of each n+i), and print, for every prime
 * Q <= Qmax, the first n <= N with q(n,k) >= Q (or "none<=N").
 * usage: brute663 k N Qmax
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc,char**argv){
    if(argc<4){ fprintf(stderr,"usage: %s k N Qmax\n",argv[0]); return 1; }
    int k=atoi(argv[1]); unsigned long long N=strtoull(argv[2],0,10); int Qmax=atoi(argv[3]);
    int pr[400], np=0;
    for(int x=2; x<=Qmax+200 && np<400; x++){ int ok=1; for(int d=2; d*d<=x; d++) if(x%d==0){ok=0;break;} if(ok) pr[np++]=x; }
    unsigned long long first[400]; for(int i=0;i<400;i++) first[i]=0;
    int best=0;               /* largest index j such that first[0..j] are all known */
    for(unsigned long long n=1; n<=N; n++){
        int j=0;
        for(;;){
            unsigned long long p=pr[j]; int div=0;
            for(int i=1;i<=k;i++) if((n+(unsigned long long)i)%p==0){ div=1; break; }
            if(!div) break;
            j++;
        }
        /* q(n,k) = pr[j]; so q(n,k) >= pr[t] for all t <= j */
        if(j>best){ for(int t=best+1;t<=j;t++) if(!first[t]) first[t]=n; best=j; }
    }
    for(int t=0;t<np && pr[t]<=Qmax;t++){
        if(t==0){ printf("%d %d 1\n",k,pr[t]); continue; }
        if(first[t]) printf("%d %d %llu\n",k,pr[t],first[t]); else printf("%d %d none<=%llu\n",k,pr[t],N);
    }
    return 0;
}
