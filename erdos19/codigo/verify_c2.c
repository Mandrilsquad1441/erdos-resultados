/* Second, independent verifier (C), variant 2: same checks, faster multiplier canonical form (line-through-0 vector).
   Second, independent verifier (C) for the cyclic EFL certificates (written separately from the census code).
   For every certificate line it rebuilds all lines as point bitmasks, checks that every pair of Z_n lies in exactly
   one line, that the colouring uses colours < n with pairwise disjoint lines in each colour class, and that no two
   listed spaces are equivalent under a multiplier x -> u x (128-bit fingerprint of the least multiplier image). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
static int g(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
#define HS (1u<<24)
static u64 *hk1,*hk2; static unsigned char *hu;
static int insert(u64 a,u64 b){ u64 h=(a^(b*0x9E3779B97F4A7C15ULL))&(HS-1); while(hu[h]){ if(hk1[h]==a&&hk2[h]==b) return 0; h=(h+1)&(HS-1);} hu[h]=1;hk1[h]=a;hk2[h]=b; return 1; }
static char buf[1<<16];
int main(int argc,char**argv){
  hk1=calloc(HS,8);hk2=calloc(HS,8);hu=calloc(HS,1);
  long long tot=0,bad=0,eq=0,gen=0; int nseen=-1; long long inserted=0;
  for(int fi=1;fi<argc;fi++){
    char cmd[1024]; snprintf(cmd,sizeof cmd,"gzip -dc '%s'",argv[fi]); FILE*f=popen(cmd,"r");
    while(fgets(buf,sizeof buf,f)){
      size_t len=strlen(buf); while(len&&(buf[len-1]=='\n'||buf[len-1]=='\r')) buf[--len]=0; if(!len) continue;
      char *p=buf; int n=strtol(p,&p,10); if(*p!=';'){printf("parse\n");return 1;} p++;
      if(nseen>=0 && n!=nseen){ printf("n=%d verified=%lld\n",nseen,inserted); inserted=0; memset(hu,0,HS);} nseen=n;
      // orbits
      static u64 L[4096]; static int orbstart[256],orblen[256]; int nl=0,no=0;
      while(*p && *p!=';'){
        int el[64],m=0; while(1){ el[m++]=strtol(p,&p,10); if(*p==','){p++;continue;} break; }
        if(*p=='s') p++;
        if(*p==' ') p++;
        u64 base=0; for(int i=0;i<m;i++){ if(el[i]<0||el[i]>=n){printf("range\n");return 1;} base|=1ULL<<el[i]; }
        if(__builtin_popcountll(base)!=m||m<2){printf("FAIL bad set\n");bad++;}
        orbstart[no]=nl; int k=0;
        for(int t=0;t<n;t++){ u64 s=0; for(int i=0;i<m;i++) s|=1ULL<<((el[i]+t)%n); if(t>0 && s==L[orbstart[no]]) break; L[nl++]=s; k++; }
        orblen[no]=k; no++;
      }
      if(*p!=';'){printf("parse2\n");return 1;} p++;
      char kind=*p; p+=2;
      // pair coverage
      static unsigned char cov[64][64]; memset(cov,0,sizeof cov); long long pairs=0; int ok=1;
      for(int i=0;i<nl;i++){ int pts[64],m=0; for(int x=0;x<n;x++) if(L[i]>>x&1) pts[m++]=x;
        for(int a=0;a<m;a++) for(int b=a+1;b<m;b++){ if(cov[pts[a]][pts[b]]){ok=0;} cov[pts[a]][pts[b]]=1; pairs++; } }
      if(pairs!=(long long)n*(n-1)/2) ok=0;
      { u64 *srt=malloc(nl*8); memcpy(srt,L,nl*8); qsort(srt,nl,8,cmpu); for(int i=1;i<nl;i++) if(srt[i]==srt[i-1]) ok=0; free(srt); }
      // colouring
      static int colr[4096];
      if(kind=='E'){ eq++; for(int o=0;o<no;o++){ int s=strtol(p,&p,10); if(*p==',')p++; if(orblen[o]!=n) ok=0; for(int t=0;t<orblen[o];t++) colr[orbstart[o]+t]=(t+s)%n; } }
      else if(kind=='G'){ gen++; if((int)strlen(p)!=nl) ok=0; else for(int i=0;i<nl;i++) colr[i]=p[i]-48; }
      else ok=0;
      u64 cm[64]; memset(cm,0,sizeof cm);
      for(int i=0;i<nl && ok;i++){ int c=colr[i]; if(c<0||c>=n){ok=0;break;} if(cm[c]&L[i]){ok=0;break;} cm[c]|=L[i]; }
      // multiplier fingerprint via the "line through 0" vector: f(x) = the line containing 0 and x (x=1..n-1).
      // Under x -> u x the space maps to f_u(x) = u * f(u^{-1} x).  Canonical form = lexicographically least vector over units u.
      static u64 f0[64]; for(int x=0;x<n;x++) f0[x]=0;
      for(int i=0;i<nl;i++) if(L[i]&1ULL){ u64 Q=L[i]&~1ULL; while(Q){ int x=__builtin_ctzll(Q); Q&=Q-1; if(f0[x]){ok=0;} f0[x]=L[i]; } }
      for(int x=1;x<n;x++) if(!f0[x]) ok=0;
      static u64 best[64],cur[64]; int have=0;
      for(int u=1;u<n;u++){ if(g(u,n)!=1) continue; int ui=1; while((ui*u)%n!=1) ui++;
        int state= have?0:-1; /* 0: equal so far, -1: already smaller */
        for(int x=1;x<n;x++){ u64 M=f0[(x*ui)%n], r=0; while(M){ int y=__builtin_ctzll(M); M&=M-1; r|=1ULL<<((y*u)%n); } cur[x]=r;
          if(state==0){ if(cur[x]>best[x]){ state=1; break; } if(cur[x]<best[x]) state=-1; } }
        if(state==-1){ for(int x=1;x<n;x++) best[x]=cur[x]; have=1; } }
      u64 h1=1469598103934665603ULL,h2=0x243F6A8885A308D3ULL; for(int x=1;x<n;x++){ h1=(h1^best[x])*1099511628211ULL; h2=(h2+best[x]*0x9E3779B97F4A7C15ULL); h2^=h2>>29; h2*=0xBF58476D1CE4E5B9ULL; }
      h1^=(u64)n<<56;
      if(!insert(h1,h2)){ ok=0; printf("duplicate class\n"); }
      inserted++; tot++;
      if(!ok){ bad++; printf("FAIL n=%d line: %.200s\n",n,buf); }
    }
    pclose(f);
  }
  if(nseen>=0) printf("n=%d verified=%lld\n",nseen,inserted);
  printf("total=%lld equivariant=%lld general=%lld failures=%lld\n",tot,eq,gen,bad);
  return bad?1:0;
}
