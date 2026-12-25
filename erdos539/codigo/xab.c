// xab.c -- set comparison of the level lists of a539 (packed keys mod transpose) and b539 (one byte per
// symbol, reading order L(p_t,p_m),L(p_m,p_t), no transpose reduction).  Every B pattern is decoded,
// its A-canonical key (mod transpose) is computed and looked up in A's list; we also count which A
// classes are hit and how many B patterns fall in each (1 if self-transpose, else 2).
// usage: xab k A_file B_file
#define NO_MAIN
#include "a539.c"
int main(int argc,char**argv){
  int k=atoi(argv[1]); int kl=keylen(k); int bl=k*(k-1);
  KSet SA; ks_init(&SA,kl); FILE*f=fopen(argv[2],"rb"); unsigned char key[256];
  while(fread(key,1,kl,f)==(size_t)kl) ks_insert(&SA,key,0); fclose(f);
  size_t na=SA.n; int*hits=calloc(na+1,sizeof(int)); unsigned char*selfA=calloc(na+1,1);
  f=fopen(argv[3],"rb"); unsigned char sym[256]; long nb=0, miss=0;
  while(fread(sym,1,bl,f)==(size_t)bl){
    unsigned char M[MAXN][MAXN]; memset(M,0,sizeof M); int pos=0;
    for(int m=1;m<k;m++) for(int t=0;t<m;t++){ M[t][m]=sym[pos++]; M[m][t]=sym[pos++]; }
    int self=canon_key(M,k,key); nb++;
    uint64_t h=hkey(key,kl)&(SA.tcap-1); long idx=-1;
    while(SA.tab[h]!=0xffffffffu){ if(!memcmp(SA.keys+(size_t)SA.tab[h]*kl,key,kl)){ idx=SA.tab[h]; break; } h=(h+1)&(SA.tcap-1); }
    if(idx<0){ miss++; continue; }
    hits[idx]++; selfA[idx]=self;
  }
  long bad=0, unhit=0; for(size_t i=0;i<na;i++){ if(!hits[i]) unhit++; else if(hits[i]!=(selfA[i]?1:2)) bad++; }
  printf("k=%d A_classes=%zu B_patterns=%ld B_not_in_A=%ld A_classes_not_hit=%ld wrong_multiplicity=%ld\n",k,na,nb,miss,unhit,bad);
  return (miss||unhit||bad)?1:0;
}
