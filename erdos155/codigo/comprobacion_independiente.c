// coordinator's own check for #155 (written without reading the lane's dts_enum.c / ord_sweep.c).
// Exhaustive search for 2-row difference triangle sets: two Golomb rulers with m=J+1 marks each,
// both of length <= S, whose difference sets are disjoint. WLOG row 1 is the longer one (L1 >= L2)
// and is taken up to reflection (first gap <= last gap). Row 2: every orientation (duplicates are
// removed at the end by a canonical form). Pruning: the r marks still to place after the last mark x
// need x + G(r) <= limit, G = optimal Golomb ruler lengths (0,1,3,6,11,17,25,34,44,55,72).
// usage: d155 J S   -> prints every distinct example (up to reflection of each row and swapping rows)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
static int J,m,S; static const int G[]={0,1,3,6,11,17,25,34,44,55,72,85,106};
static int r1[16],r2[16]; static long long pfx=0; static int part=0,nparts=1; static long long nodes=0,found=0;
static int sols[4096][32]; static int nsol=0;
static void canon(const int*a,int L,int*out){ int b[16]; for(int i=0;i<m;i++) b[i]=L-a[m-1-i];
  int lt=0; for(int i=0;i<m;i++){ if(a[i]!=b[i]){ lt=a[i]<b[i]; break; } }
  memcpy(out, lt?a:b, sizeof(int)*m); }
static void record(void){ int x[16],y[16]; canon(r1,r1[m-1],x); canon(r2,r2[m-1],y);
  int sw=0; for(int i=0;i<m;i++){ if(x[i]!=y[i]){ sw=(y[i]<x[i]); break; } }
  int key[32]; if(!sw){ memcpy(key,x,sizeof(int)*m); memcpy(key+m,y,sizeof(int)*m);} else { memcpy(key,y,sizeof(int)*m); memcpy(key+m,x,sizeof(int)*m);} 
  for(int s=0;s<nsol;s++) if(!memcmp(sols[s],key,sizeof(int)*2*m)) return;
  if(nsol<4096){ memcpy(sols[nsol++],key,sizeof(int)*2*m);} }
static inline int minsum(u128 used,int r,int cap){ int sum=0; for(int d=1; r>0 && d<=cap; d++) if(!((used>>d)&1)){ sum+=d; r--; } return r>0?100000:sum; }
static void dfs2(int k,u128 used,int lim){ nodes++;
  if(k==m){ found++; record(); return; }
  int x=r2[k-1]; int rr=m-k; if(x+minsum(used,rr,lim-x)>lim) return;
  for(int p=x+1; p+G[m-1-k]<=lim; p++){
    u128 nd=0; int ok=1;
    for(int i=0;i<k;i++){ int d=p-r2[i]; u128 bit=((u128)1)<<d; if(used&bit){ok=0;break;} nd|=bit; }
    if(!ok) continue; r2[k]=p; dfs2(k+1,used|nd,lim); }
}
static void dfs1(int k,u128 used){ nodes++;
  if(k==3){ long long id=pfx++; if(id%nparts!=part) return; }
  if(k==m){ int L1=r1[m-1]; if(r1[1]-r1[0] > r1[m-1]-r1[m-2]) return; // reflection of row 1
    r2[0]=0; dfs2(1,used,L1); return; }
  int x=r1[k-1]; int rr=m-k; if(x+minsum(used,rr,S-x)>S) return;
  for(int p=x+1; p+G[m-1-k]<=S; p++){
    u128 nd=0; int ok=1;
    for(int i=0;i<k;i++){ int d=p-r1[i]; u128 bit=((u128)1)<<d; if(used&bit){ok=0;break;} nd|=bit; }
    if(!ok) continue; r1[k]=p; dfs1(k+1,used|nd); }
}
int main(int argc,char**argv){ J=atoi(argv[1]); S=atoi(argv[2]); m=J+1; if(argc>4){part=atoi(argv[3]); nparts=atoi(argv[4]);} if(S>127){fprintf(stderr,"S<=127\n");return 1;}
  r1[0]=0; dfs1(1,0);
  printf("part %d/%d ",part,nparts); printf("J=%d S=%d: raw solutions %lld, distinct examples %d, nodes %lld\n",J,S,found,nsol,nodes);
  for(int s=0;s<nsol;s++){ printf("  scope %d: {",sols[s][m-1]>sols[s][2*m-1]?sols[s][m-1]:sols[s][2*m-1]);
    for(int i=0;i<m;i++) printf("%s%d",i?",":"",sols[s][i]); printf("} {"); for(int i=0;i<m;i++) printf("%s%d",i?",":"",sols[s][m+i]); printf("}\n"); }
  return 0; }
