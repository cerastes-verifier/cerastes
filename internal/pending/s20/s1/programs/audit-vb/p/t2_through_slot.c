#include <cerastes.h>
#include <stddef.h>
struct M { int m[3]; int n; };
struct P { int x; int y; };
CERASTES_PURE bool all7(int k, const int *p, int n) { return !(0 <= k && k < n) || p[k] == 7; }
CERASTES_PURE bool y3(int k, const struct P *p, int n) { return !(0 <= k && k < n) || p[k].y == 3; }
int one(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && *p == 7) CERASTES_ENSURES(r, cerastes_owns(*p) && r == 7) { return *p; }
int many(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0 && cerastes_forall(all7, p, n)) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 7) { return p[0]; }
// the value is used only by a callee's contract, through the address
int by_address(void) CERASTES_ENSURES(r, r == 7)
{
  struct M t = {{7, 7, 7}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; i = i + 1; }
  return one(&t.m[1]);
}
// only by a callee's quantifier
int by_forall(void) CERASTES_ENSURES(r, r == 7)
{
  struct M t = {{7, 7, 7}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; i = i + 1; }
  return many(t.m, 3);
}
// a quantifier of the contract over a range, not named in the invariant, before and after
void keep_forall(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(y3, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(y3, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = i; i = i + 1; }
}
// `old` in the postcondition, after two loops
void keep_old(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1].y == cerastes_old(p[1].y) && p[n - 1].y == cerastes_old(p[n - 1].y))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = i; i = i + 1; }
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
// a structure copy and a pointer read after the loop
int copied(void) CERASTES_ENSURES(r, r == 14)
{
  struct M t = {{7, 7, 7}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; i = i + 1; }
  struct M u = t;
  int *q = &t.m[0];
  q = q + 2;
  return u.m[1] + *q;
}
