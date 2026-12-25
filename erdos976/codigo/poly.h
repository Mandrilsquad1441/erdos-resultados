/* poly.h - polynomial definitions shared by pa.c (MR) and pb*.c */
#include <stdint.h>
typedef unsigned __int128 u128;
typedef unsigned long long u64;
/* id: 1 = x^2+1, 2 = x^2+x+1, 3 = x^2+2, 4 = x^3+2, 5 = x^4+1 */
static int poly_deg(int id){ return id<=3?2:(id==4?3:4); }
static u128 fval(int id, u64 m){
  u128 M=m;
  switch(id){
    case 1: return M*M+1;
    case 2: return M*M+M+1;
    case 3: return M*M+2;
    case 4: return M*M*M+2;
    case 5: return M*M*M*M+1;
  }
  return 0;
}
/* f(m) mod p, p < 2^31 */
static u64 fmodp(int id, u64 m, u64 p){
  u64 r=m%p;
  switch(id){
    case 1: return (r*r+1)%p;
    case 2: return (r*r+r+1)%p;
    case 3: return (r*r+2)%p;
    case 4: return ((r*r%p)*r+2)%p;
    case 5: { u64 s=r*r%p; return (s*s+1)%p; }
  }
  return 0;
}
