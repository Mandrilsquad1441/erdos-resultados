// Erdos #129 (literal definition). Program B, written separately from check_a.py / pack.py.
// (1) e(G) >= 3 tau(G) for all 2^21 labelled graphs on 7 vertices (lemma of Bitmatico, re-checked).
// (2) R(n;3,r) straight from the definition, exhaustively, for (n,r) = (4,2),(4,3),(5,2),(5,3).
// (3) Kirkman colourings from kts_M.txt (M = 9, 15, 21): for every j, colours = groups of j triangles inside a parallel
//     class (leftover triangles go to the FIRST group); tau of every colour class is computed on the edge colouring
//     (all monochromatic triangles), by trying every vertex set of size j-1.
// (4) The 7-colouring of K_10 and the colourings of K_11 (8 colours) and K_12 (9, 10 colours) in pack_N_r.txt: tau >= 2 for every colour.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int col[32][32];
static int tauge(int M,int r,int j){ // 1 iff every colour 0..r-1 keeps a monochromatic triangle after deleting any j-1 vertices
    static unsigned tri[128][2000]; static int nt[128];
    for(int c=0;c<r;c++) nt[c]=0;
    for(int a=0;a<M;a++)for(int b=a+1;b<M;b++)for(int c=b+1;c<M;c++)
        if(col[a][b]==col[b][c]&&col[a][b]==col[a][c]){int k=col[a][b]; if(k<r) tri[k][nt[k]++]=(1u<<a)|(1u<<b)|(1u<<c);}
    for(int c=0;c<r;c++){ if(!nt[c]) return 0;
        // enumerate subsets D of size j-1
        if(j==1) continue;
        unsigned D=(1u<<(j-1))-1, lim=1u<<M;
        while(D<lim){ int ok=0; for(int t=0;t<nt[c];t++) if(!(tri[c][t]&D)){ok=1;break;} if(!ok) return 0;
            unsigned x=D&-D, y=D+x; D=(((D^y)>>2)/x)|y; }
    }
    return 1;
}
static void part1(void){
    int n=7, ne=21, eu[21],ev[21],k=0; for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){eu[k]=a;ev[k]=b;k++;}
    int idx[7][7]; for(int i=0;i<ne;i++){idx[eu[i]][ev[i]]=idx[ev[i]][eu[i]]=i;}
    unsigned tm[35],tv[35]; int ntri=0;
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++){tm[ntri]=(1u<<idx[a][b])|(1u<<idx[b][c])|(1u<<idx[a][c]);tv[ntri]=(1u<<a)|(1u<<b)|(1u<<c);ntri++;}
    long long eq=0;
    for(unsigned g=0;g<(1u<<ne);g++){
        unsigned T[35]; int m=0; for(int t=0;t<ntri;t++) if((g&tm[t])==tm[t]) T[m++]=tv[t];
        int tau=8; for(unsigned S=0;S<128;S++){ int pc=__builtin_popcount(S); if(pc>=tau) continue; int ok=1; for(int t=0;t<m;t++) if(!(T[t]&S)){ok=0;break;} if(ok) tau=pc; }
        int e=__builtin_popcount(g); if(e<3*tau){ printf("LEMMA FAILS\n"); exit(1);} if(e==3*tau) eq++;
    }
    printf("(1) e >= 3 tau holds for all 2097152 labelled graphs on 7 vertices (equality in %lld of them)\n",eq);
}
static int hasP(int N,int n,int r){ // current col: does every n-set contain a triangle of every colour?
    return tauge(N,r,N-n+1);
}
static int existsBad(int N,int n,int r){ // exhaustive over r^(C(N,2)) colourings
    int ne=N*(N-1)/2, eu[64],ev[64],k=0; for(int a=0;a<N;a++)for(int b=a+1;b<N;b++){eu[k]=a;ev[k]=b;k++;}
    long long tot=1; for(int i=0;i<ne;i++) tot*=r;
    for(long long x=0;x<tot;x++){ long long y=x; for(int i=0;i<ne;i++){ col[eu[i]][ev[i]]=col[ev[i]][eu[i]]=y%r; y/=r; }
        if(hasP(N,n,r)) return 1; }
    return 0;
}
static void part2(void){
    int cases[4][2]={{4,2},{4,3},{5,2},{5,3}};
    for(int i=0;i<4;i++){ int n=cases[i][0], r=cases[i][1]; int N=n; while(N<n || existsBad(N,n,r)) N++; // R = least N>=n with no bad colouring
        printf("(2) definition, exhaustive: R(%d;3,%d) = %d\n",n,r,N); }
}
static void part3(void){
    int Ms[3]={9,15,21};
    for(int mi=0;mi<3;mi++){ int M=Ms[mi]; char fn[64]; sprintf(fn,"kts_%d.txt",M); FILE*f=fopen(fn,"r"); if(!f){printf("missing %s\n",fn);continue;}
        int nc=(M-1)/2, per=M/3; static int T[16][8][3];
        for(int c=0;c<nc;c++)for(int t=0;t<per;t++) if(fscanf(f," %d,%d,%d",&T[c][t][0],&T[c][t][1],&T[c][t][2])!=3){printf("bad file\n");exit(1);}
        fclose(f);
        for(int j=1;j<=per;j++){ int q=per/j, r=nc*q;
            for(int a=0;a<M;a++)for(int b=0;b<M;b++)col[a][b]=-1;
            for(int c=0;c<nc;c++)for(int t=0;t<per;t++){ int rem=per-q*j; int g = t<rem ? 0 : (t-rem)/j; int k=c*q+g;
                for(int u=0;u<3;u++)for(int v=u+1;v<3;v++){int a=T[c][t][u],b=T[c][t][v]; if(col[a][b]!=-1){printf("pair twice\n");exit(1);} col[a][b]=col[b][a]=k;} }
            for(int a=0;a<M;a++)for(int b=a+1;b<M;b++) if(col[a][b]<0){printf("uncoloured\n");exit(1);}
            int ok=tauge(M,r,j); int rmin=(M*(M+1))/(6*(j+1))+1; // least r with 6 r (j+1) > M(M+1)
            while(6*(rmin-1)*(j+1)>M*(M+1)) rmin--; while(6*rmin*(j+1)<=M*(M+1)) rmin++;
            printf("(3) M=%d j=%d: %d colours, every colour has tau >= %d: %s; so R(%d;3,r) >= %d for r <= %d; upper bound %d holds for r >= %d%s\n",M,j,r,j,ok?"yes":"NO",M-j+1,M+1,r,M+1,rmin, rmin<=r?"  [exact cells]":"");
            if(!ok) exit(1);
        } }
}
static void part4(const char*fn,int N,int r){
    FILE*f=fopen(fn,"r"); if(!f){printf("(4) %s not present\n",fn);return;}
    for(int a=0;a<N;a++)for(int b=0;b<N;b++)col[a][b]=0; // unused edges get colour 0
    int seen[32][32]; memset(seen,0,sizeof seen);
    int c,a,b,cnt=0; while(fscanf(f,"%d %d %d",&c,&a,&b)==3){ if(seen[a][b]){printf("edge twice\n");exit(1);} seen[a][b]=seen[b][a]=1; col[a][b]=col[b][a]=c; cnt++; }
    fclose(f);
    int ok=tauge(N,r,2);
    printf("(4) %s: %d-colouring of K_%d (%d edges listed), every colour has tau >= 2, i.e. every %d-set has a triangle of every colour: %s\n",fn,r,N,cnt,N-1,ok?"yes":"NO");
    if(!ok) exit(1);
}
int main(void){ setvbuf(stdout,NULL,_IOLBF,0); part1(); part2(); part3(); part4("pack_10_7.txt",10,7); part4("pack_11_8.txt",11,8); part4("pack_12_9.txt",12,9); part4("pack_12_10.txt",12,10); printf("program B: all checks passed\n"); return 0; }
