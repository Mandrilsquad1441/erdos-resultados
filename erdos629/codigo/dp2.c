// Closure of (a,b)-pair types under OR/AND, switch, blow-up, HMT step. usage: dp K primfile [CAP]
// primfile lines: a b M N name
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
#define LIM 4000000000000ULL
#define KM 24
typedef struct {u64 M,N; int rule; int ch[3][2]; u64 cm[3][2]; char name[24];} P; // rule:0 prim,1 OR,2 AND,3 SW,4 R3,5 R4,6 flip
typedef struct {P *p; int n,cap;} Fr;
static Fr F[KM+1][KM+1], W; static int CAP=48,K;
static int mulok(u64 x,u64 y){return (double)x*(double)y<=(double)LIM;}
static void ins(Fr*f,P c){ if(c.M>LIM||c.N>LIM)return;
  int lo=0,hi=f->n; while(lo<hi){int m=(lo+hi)/2; if(f->p[m].M<c.M)lo=m+1;else hi=m;} // first index with M>=c.M
  if(lo>0&&f->p[lo-1].N<=c.N)return; if(lo<f->n&&f->p[lo].M==c.M&&f->p[lo].N<=c.N)return;
  int j=lo;while(j<f->n&&f->p[j].N>=c.N)j++; // remove [lo,j)
  if(j==lo){ if(f->n==f->cap){f->cap=f->cap*2+16;f->p=realloc(f->p,f->cap*sizeof(P));} memmove(f->p+lo+1,f->p+lo,(f->n-lo)*sizeof(P));f->n++;}
  else if(j>lo+1){memmove(f->p+lo+1,f->p+j,(f->n-j)*sizeof(P));f->n-=j-lo-1;}
  f->p[lo]=c;}
#include <math.h>
static double FOC=0,CEN=0;
static void thin(Fr*f){ if(f->n<=CAP)return; char*keep=calloc(f->n,1);keep[0]=keep[f->n-1]=1;int bi=0;for(int i=0;i<f->n;i++)if(f->p[i].M+f->p[i].N<f->p[bi].M+f->p[bi].N)bi=i;keep[bi]=1;
  // log-spaced in M: choose eps by bisection so that about CAP points are kept
  double lo=0,hi=20; int n=0;
  for(int it=0;it<40;it++){double eps=(lo+hi)/2;int c=0;double last=-1e9;for(int i=0;i<f->n;i++){double l=log((double)f->p[i].M)-log((double)f->p[i].N);if(keep[i]||l-last>=eps*(1+FOC*fabs(l-CEN))){c++;last=l;}}
    if(c>CAP)lo=eps;else hi=eps;}
  {double eps=hi;double last=-1e9;for(int i=0;i<f->n;i++){double l=log((double)f->p[i].M)-log((double)f->p[i].N);if(keep[i]||l-last>=eps*(1+FOC*fabs(l-CEN))){keep[i]=1;last=l;}}}
  for(int i=0;i<f->n;i++)if(keep[i])f->p[n++]=f->p[i];f->n=n;free(keep);}
static P mk(u64 M,u64 N,int rule){P c;memset(&c,0,sizeof c);c.M=M;c.N=N;c.rule=rule;return c;}
static void setch(P*c,int i,int a,int b,P*s){c->ch[i][0]=a;c->ch[i][1]=b;c->cm[i][0]=s->M;c->cm[i][1]=s->N;}
static u64 ipow(u64 x,int e,int*ok){u64 r=1;*ok=1;for(int i=0;i<e;i++){if(!mulok(r,x)){*ok=0;return 0;}r*=x;}return r;}
static P* find(int a,int b,u64 M,u64 N){Fr*f=&F[a][b];for(int i=0;i<f->n;i++)if(f->p[i].M==M&&f->p[i].N==N)return &f->p[i];return 0;}
static const char*RN[]={"prim","OR","AND","SW","R3","R4","flip"};
static void tree(int a,int b,u64 M,u64 N,int d){P*p=find(a,b,M,N);for(int i=0;i<d;i++)printf("  ");
  if(!p){printf("?? (%d,%d|%llu,%llu)\n",a,b,M,N);return;}
  printf("(%d,%d) type (%llu,%llu) %s %s\n",a,b,M,N,RN[p->rule],p->name);
  if(p->rule==0)return; int nc=p->rule==3?3:(p->rule>=5?1:2);
  for(int i=0;i<nc;i++)tree(p->ch[i][0],p->ch[i][1],p->cm[i][0],p->cm[i][1],d+1);}
int main(int argc,char**argv){K=atoi(argv[1]);if(getenv("FOC"))FOC=atof(getenv("FOC"));if(argc>3)CAP=atoi(argv[3]);
  int pa[256],pb[256],np=0;u64 pM[256],pN[256];char pn[256][24];
  FILE*f=fopen(argv[2],"r");while(fscanf(f,"%d %d %llu %llu %23s",&pa[np],&pb[np],&pM[np],&pN[np],pn[np])==5)np++;fclose(f);
  for(int s=2;s<=2*K;s++){
    for(int a=1;a<s;a++){int b=s-a;if(a>K||b>K)continue;Fr*d=&F[a][b];
      for(int i=0;i<np;i++){ if(pa[i]==a&&pb[i]==b){P c=mk(pM[i],pN[i],0);strcpy(c.name,pn[i]);ins(d,c);}
        if(pa[i]==b&&pb[i]==a){P c=mk(pN[i],pM[i],0);strcpy(c.name,pn[i]);strcat(c.name,"^T");ins(d,c);} }
      for(int b1=1;b1<=b/2;b1++){int b2=b-b1;Fr*x=&F[a][b1],*y=&F[a][b2];
        for(int i=0;i<x->n;i++)for(int j=0;j<y->n;j++){ if(!mulok(x->p[i].N,y->p[j].N))continue;
          P c=mk(x->p[i].M+y->p[j].M,x->p[i].N*y->p[j].N,1);setch(&c,0,a,b1,&x->p[i]);setch(&c,1,a,b2,&y->p[j]);ins(d,c);}}
      for(int a1=1;a1<=a/2;a1++){int a2=a-a1;Fr*x=&F[a1][b],*y=&F[a2][b];
        for(int i=0;i<x->n;i++)for(int j=0;j<y->n;j++){ if(!mulok(x->p[i].M,y->p[j].M))continue;
          P c=mk(x->p[i].M*y->p[j].M,x->p[i].N+y->p[j].N,2);setch(&c,0,a1,b,&x->p[i]);setch(&c,1,a2,b,&y->p[j]);ins(d,c);}}
      for(int a0=1;a0<a;a0++)for(int b0=1;b0<b;b0++){Fr*f0=&F[a0][b0],*f1=&F[a-a0][b],*f2=&F[a][b-b0];
        for(int i=0;i<f0->n;i++)for(int j=0;j<f1->n;j++){ if(!mulok(f0->p[i].M,f1->p[j].M))continue; u64 mm=f0->p[i].M*f1->p[j].M;
          for(int k=0;k<f2->n;k++){ if(!mulok(f0->p[i].N,f2->p[k].N))continue;
            P c=mk(mm+f2->p[k].M,f0->p[i].N*f2->p[k].N+f1->p[j].N,3);setch(&c,0,a0,b0,&f0->p[i]);setch(&c,1,a-a0,b,&f1->p[j]);setch(&c,2,a,b-b0,&f2->p[k]);ins(d,c);}}}
      for(int r=1;r<=a;r++){if(a%r)continue;for(int t=1;t<=b;t++){if(b%t||(r==1&&t==1)||(r==a&&t==b))continue;Fr*o=&F[r][t],*in=&F[a/r][b/t];
        for(int i=0;i<o->n;i++)for(int j=0;j<in->n;j++){int ok1,ok2;u64 x=ipow(in->p[j].M,r,&ok1),y=ipow(in->p[j].N,t,&ok2);
          if(!ok1||!ok2||!mulok(o->p[i].M,x)||!mulok(o->p[i].N,y))continue;
          P c=mk(o->p[i].M*x,o->p[i].N*y,4);setch(&c,0,r,t,&o->p[i]);setch(&c,1,a/r,b/t,&in->p[j]);ins(d,c);}}}
      if(a==b&&a>=3){Fr*x=&F[a-2][a-2];for(int i=0;i<x->n;i++){P c=mk(a*x->p[i].M+(1ULL<<(a-1)),a*x->p[i].N+(1ULL<<(a-1)),5);setch(&c,0,a-2,a-2,&x->p[i]);ins(d,c);}}
    }
    // symmetrize within this diagonal: add flips, then thin
    for(int a=1;a<s;a++){int b=s-a;if(a>K||b>K||a>b)continue;Fr*d=&F[a][b],*e=&F[b][a];int n0=d->n,n1=e->n;
      P*t0=malloc((n0+1)*sizeof(P));memcpy(t0,d->p,n0*sizeof(P));P*t1=malloc((n1+1)*sizeof(P));memcpy(t1,e->p,n1*sizeof(P));
      for(int i=0;i<n1;i++){P c=mk(t1[i].N,t1[i].M,6);setch(&c,0,b,a,&t1[i]);ins(d,c);}
      if(a!=b)for(int i=0;i<n0;i++){P c=mk(t0[i].N,t0[i].M,6);setch(&c,0,a,b,&t0[i]);ins(e,c);}
      free(t0);free(t1);}
    for(int a=1;a<s;a++){int b=s-a;if(a>K||b>K)continue;CEN=(a-b)*0.6931;thin(&F[a][b]);}
  }
  for(int k=2;k<=K;k++){Fr*d=&F[k][k];int bi=0;for(int i=0;i<d->n;i++)if(d->p[i].M+d->p[i].N<d->p[bi].M+d->p[bi].N)bi=i;
    printf("n(%d) <= %llu  (%llu,%llu)\n",k,d->p[bi].M+d->p[bi].N,d->p[bi].M,d->p[bi].N);}
  if(argc>4){ // print trees for listed k and fronts
    for(int i=4;i<argc;i++){ if(argv[i][0]=='f'){int a,b;sscanf(argv[i]+1,"%d,%d",&a,&b);printf("front (%d,%d):",a,b);for(int j=0;j<F[a][b].n;j++)printf(" (%llu,%llu)",F[a][b].p[j].M,F[a][b].p[j].N);printf("\n");}
      else{int k=atoi(argv[i]);Fr*d=&F[k][k];int bi=0;for(int j=0;j<d->n;j++)if(d->p[j].M+d->p[j].N<d->p[bi].M+d->p[bi].N)bi=j;tree(k,k,d->p[bi].M,d->p[bi].N,0);}}}
  return 0;}
