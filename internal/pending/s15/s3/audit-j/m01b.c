#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool ordered_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y); }
CERASTES_PURE bool small_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= 10); }
static const struct P T[3] = {{1, 2}, {3, 4}, {5, 50}};
int upper(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[2].y && 0 <= r)
{ (void)n; return p[2].y; }
int both(const struct P *p, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{ (void)p; (void)n; return T[1].x; }
void viaq(void) { const struct P *q = T; both(q, 3); } // F
void viaq2(int c) { struct P m[3] = {{0,0},{0,0},{0,0}}; const struct P *q = m; if (c) { q = T; } both(q, 3); } // F
void okq(void) { const struct P *q = T; int r = upper(q, 3); CERASTES_CHECK(r == 50 && T[0].x == 1 && q[1].y == 4); }
void okq2(int c) { struct P m[3] = {{0,0},{0,0},{0,0}}; const struct P *q = m; if (c) { q = T; } int r = upper(q, 3); CERASTES_CHECK(r == (c ? 50 : 0)); }
void badq(int c) { struct P m[3] = {{0,0},{2,0},{0,0}}; const struct P *q = m; if (c) { q = T; } upper(q, 3); } // F
void vacq(int c) { struct P m[3] = {{0,0},{0,0},{0,0}}; const struct P *q = m; if (c) { q = T; } upper(q, 3); CERASTES_CHECK(false); } // F
