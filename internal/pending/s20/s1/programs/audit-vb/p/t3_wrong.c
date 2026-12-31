#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct B { bool f[3]; bool g; int n; };
struct M { int m[3]; int n; };
struct Q { int *a[3]; int *b; };
struct P { int x; int y; };
CERASTES_PURE bool y3(int k, const struct P *p, int n) { return !(0 <= k && k < n) || p[k].y == 3; }
int w_bool(void) CERASTES_ENSURES(r, r == 7) // wrong: the loop clears f[2]
{
  struct B s = {{true, false, true}, false, 0};
  bool *q = &s.f[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.g = true; *q = false; i = i + 1; }
  if (s.f[2]) { return 7; }
  return 1;
}
int w_ptr(void) CERASTES_ENSURES(r, r == 9) // wrong: a[1] now points to m[0]
{
  struct M t = {{5, 9, 6}, 0};
  int y = 1;
  struct Q s = {{&t.m[0], &t.m[1], &t.m[2]}, &y};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.b = 0; s.a[1] = &t.m[0]; i = i + 1; }
  return *s.a[1];
}
void w_forall(struct P *p, struct P *q, int n) // wrong: q may be p + 1
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 < n && q == p + 1 && cerastes_forall(y3, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(y3, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = i; q->y = 4; i = i + 1; }
}
void w_vacuous(struct P *p, int n) // wrong: nothing says 3
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1].y == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = i; i = i + 1; }
}
