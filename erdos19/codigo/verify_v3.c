/* V3: a third, minimal validity checker written separately (no bitmasks, no canonical forms).
   For every certificate line: rebuild the lines as sorted point lists (translates B+t until B repeats),
   check that every pair {x,y} of Z_n lies in exactly one line, that colours are in [0,n) and that no point
   sees the same colour twice.  Prints per-n counts.  Distinctness of classes is checked by verify_c / verify_c2. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char buf[1<<17];
static int pts[2048][48], len[2048], pairline[48][48], seen[48][48];
static int cmpi(const void*a,const void*b){return *(const int*)a-*(const int*)b;}
int main(int argc,char**argv){
  long long tot=0,bad=0; int curn=-1; long long cnt=0;
  for(int fi=1;fi<argc;fi++){
    char cmd[4096]; snprintf(cmd,sizeof cmd,"gzip -dc '%s'",argv[fi]); FILE*f=popen(cmd,"r"); if(!f){perror("popen");return 2;}
    while(fgets(buf,sizeof buf,f)){
      size_t L0=strlen(buf); if(L0+1>=sizeof buf){fprintf(stderr,"line too long\n");return 2;}
      while(L0&&(buf[L0-1]=='\n')) buf[--L0]=0; if(!L0) continue;
      char*p=buf; int n=(int)strtol(p,&p,10); if(n<2||n>47||*p!=';'){printf("parse error\n");bad++;continue;} p++;
      if(n!=curn){ if(curn>=0) printf("n=%d valid=%lld\n",curn,cnt); curn=n; cnt=0; }
      int nl=0, orbstart[256], orblen[256], no=0, ok=1;
      while(*p && *p!=';'){
        int B[48],m=0; for(;;){ B[m++]=(int)strtol(p,&p,10); if(*p==','){p++;continue;} break; }
        if(*p=='s') p++; if(*p==' ') p++;
        qsort(B,m,sizeof(int),cmpi); for(int i=0;i<m;i++) if(B[i]<0||B[i]>=n||(i&&B[i]==B[i-1])) ok=0;
        if(m<2) ok=0;
        orbstart[no]=nl; int k=0;
        for(int t=0;t<n;t++){ int T[48]; for(int i=0;i<m;i++) T[i]=(B[i]+t)%n; qsort(T,m,sizeof(int),cmpi);
          if(t>0 && memcmp(T,pts[orbstart[no]],m*sizeof(int))==0) break;
          memcpy(pts[nl],T,m*sizeof(int)); len[nl]=m; nl++; k++; }
        orblen[no++]=k;
      }
      if(*p!=';'){printf("parse error 2\n");bad++;continue;} p++;
      char kind=p[0]; if(p[1]!=':'){ok=0;} p+=2;
      for(int x=0;x<n;x++) for(int y=0;y<n;y++) pairline[x][y]=-1;
      long long npairs=0;
      for(int l=0;l<nl;l++) for(int a=0;a<len[l];a++) for(int b=a+1;b<len[l];b++){ int x=pts[l][a],y=pts[l][b]; if(pairline[x][y]!=-1) ok=0; pairline[x][y]=l; npairs++; }
      if(npairs!=(long long)n*(n-1)/2) ok=0;
      static int col[2048];
      if(kind=='E'){ for(int o=0;o<no;o++){ int s=(int)strtol(p,&p,10); if(*p==',') p++; if(orblen[o]!=n) ok=0; for(int t=0;t<orblen[o];t++) col[orbstart[o]+t]=(t+s)%n; } }
      else if(kind=='G'){ if((int)strlen(p)!=nl) ok=0; else for(int l=0;l<nl;l++) col[l]=p[l]-48; }
      else ok=0;
      for(int x=0;x<n;x++) for(int c=0;c<n;c++) seen[x][c]=0;
      for(int l=0;l<nl&&ok;l++){ if(col[l]<0||col[l]>=n){ok=0;break;} for(int a=0;a<len[l];a++){ int x=pts[l][a]; if(seen[x][col[l]]){ok=0;break;} seen[x][col[l]]=1; } }
      tot++; if(ok) cnt++; else { bad++; printf("INVALID n=%d: %.150s\n",n,buf); }
    }
    pclose(f);
  }
  if(curn>=0) printf("n=%d valid=%lld\n",curn,cnt);
  printf("total=%lld invalid=%lld\n",tot,bad);
  return bad?1:0;
}
