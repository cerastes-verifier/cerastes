#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool small_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (1 <= p[i].x && p[i].x <= 10); }
static const struct P T[3] = {{0, 2}, {3, 4}, {5, 50}};
static const struct P V[3] = {{4, 2}, {3, 4}, {5, 50}};
int f1(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 100 / p[0].x >= 0)
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{ (void)p; (void)n; return T[1].x; }
int f2(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 100 / T[0].x >= 0) // F
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{ (void)p; (void)n; return T[1].x; }
int f3(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 1 <= V[0].x && V[0].x <= 10 && 100 / T[0].x >= 0) // F
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{ (void)p; (void)n; return T[1].x; }
int f4(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n))
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 100 / T[0].x >= 0) // F
{ (void)p; (void)n; return T[1].x; }
int f5(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 1 <= T[1].x && T[1].x <= 10)
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 100 / T[1].x >= 0 && r == T[1].x)
{ (void)p; (void)n; return T[1].x; }
