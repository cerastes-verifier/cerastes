#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct C { char c; char d; };
struct X { int m[2][3]; int n; };
struct M { int m[3]; int n; };
struct P { int x; int y; };
CERASTES_PURE int zeros(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, 0 <= r && r <= n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : zeros(a, n - 1) + (a[n - 1] == 0 ? 1 : 0);
}
size_t length(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

// by a string atom only
size_t by_string(void) CERASTES_ENSURES(r, r == 3)
{
  char w[4] = {'a', 'b', 'c', 0};
  struct C s = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.c = 'x'; i = i + 1; }
  return length(w);
}
// by a recursive pure function's application over the range
void by_pure(struct M *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && zeros(p->m, 3) == 2)
    CERASTES_ENSURES(cerastes_owns(*p) && zeros(p->m, 3) == 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { p->n = i; i = i + 1; }
}
int matrix(void) CERASTES_ENSURES(r, r == 11)
{
  struct X t = {{{1, 2, 3}, {4, 5, 6}}, 0};
  int u[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; i = i + 1; }
  int *row = t.m[1];
  return row[1] + u[1][0][1];
}
// a user's invariant that speaks of the entry's values by a quantifier, beside the kept row
CERASTES_PURE bool y3(int k, const struct P *p, int n) { return !(0 <= k && k < n) || p[k].y == 3; }
int beside_user(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && cerastes_forall(y3, p, n) && p[1].y == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_forall(y3, p, n) && r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(y3, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = p[i].y; i = i + 1; }
  return p[1].x == 3 ? p[1].y : p[1].y;
}
