#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef long long ll; typedef __int128 i128;
/* alpha = P/Q rational. gamma s <= t  exactly, i.e. s*sqrt(Q-P) <= (t-s)*sqrt(Q) + s*sqrt(P) */
static int gamma_le(ll P, ll Q, ll s, ll t){
  if (s < 0) return 1; if (t < s) return 0;
  /* s^2 (Q-P) <= (t-s)^2 Q + s^2 P + 2 (t-s) s sqrt(PQ) */
  i128 L = (i128)s*s*(Q-2*P) - (i128)(t-s)*(t-s)*Q;
  if (L <= 0) return 1;
  i128 R2 = (i128)4*(t-s)*(t-s)*s*s*P*Q;
  return L*L <= R2;
}
static ll floor_t_over_gamma(ll P, ll Q, ll t){ ll s=0; while (gamma_le(P,Q,s+1,t)) s++; return s; }
/* poor test: count of a colour 'e' among C(sz,2) edges; poor iff e <= (P/Q) sz(sz-1)/2 */
static int poorcnt(ll e, ll sz, ll P, ll Q){ return (i128)2*e*Q <= (i128)P*sz*(sz-1); }
