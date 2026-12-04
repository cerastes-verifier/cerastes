// audit C-a item 6: in a check and a loop invariant: the forms inside an index; folded integer constants; pure functions
#include <cerastes.h>
#include <stddef.h>
int g[8];
int h[4];
struct G { int x; int y; } gs;
void k01(void) { int a[4] = {0, 0, 0, 0}; int *p = a; int *q = a + 1; CERASTES_CHECK(a[q - p] == 0); }                      // L7 index: difference in a check
void k02(void) { int a[4] = {0, 0, 0, 0}; int *p = a; int *q = a + 1; CERASTES_CHECK(a[p < q] == 0); }                      // L8 index: ordering
void k03(void) { int a[4] = {0, 0, 0, 0}; int *p = a; int *q = a + 1; CERASTES_CHECK(a[(p + 1 == q) ? 1 : 0] == 0); }       // L9 index: p + 1
void k04(int n) CERASTES_REQUIRES(0 <= n) {
  int a[4] = {0, 0, 0, 0}; int *p = a; int *q = a + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && a[q - p] == 0)                                                        // L12 index in an invariant
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
}
void k05(void) { CERASTES_CHECK(g + 1 != NULL); }                                                              // L16
void k06(int i) { CERASTES_CHECK(i >= 0 || g + 1 != NULL); }                                                   // L17 later operand
void k07(void) { CERASTES_CHECK(&g[1] < &g[2]); }                                                              // L18
void k08(int i) { CERASTES_CHECK(i >= 0 || &g[1] < &g[2]); }                                                   // L19
void k09(void) { CERASTES_CHECK(&g[3] - g == 3); }                                                             // L20
void k10(int i) { CERASTES_CHECK(i >= 0 || &g[3] - g == 3); }                                                  // L21
void k11(void) { CERASTES_CHECK(&gs.x < &gs.y); }                                                              // L22
void k12(void) { CERASTES_CHECK(&g[1] != &h[1]); }                                                             // L23 (what is this today?)
void k13(void) { CERASTES_CHECK(g < h); }                                                                      // L24 two globals: not folded: a statement, false -> check fails (not a rejection)
void k14(void) { CERASTES_CHECK(h - g != 99); }                                                                // L25 two globals: pointer-comparison row
CERASTES_PURE int pb1(const int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p, n)) { return *(p + 1); }      // L26 pure body
CERASTES_PURE long pb2(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3)) { return q - p; }   // L27
CERASTES_PURE bool pb3(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3)) { return p < q; }   // L28
CERASTES_PURE bool pb4(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3)) { return p + 1 == q; }  // L29
CERASTES_PURE bool pb5(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3) && p <= q) { return true; }  // L30 own requires
CERASTES_PURE bool pb6(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3)) CERASTES_ENSURES(r, r == (q - p == 1)) { return true; }  // L31 own ensures
CERASTES_PURE bool pb7(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3) && &p[1] != q) { return true; }  // L32 own requires: &p[1] (Subscript form)
int use(int *p, int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_reads_range(q, 3) && pb1(p, 3) + pb2(p, q) + pb3(p, q) + pb4(p, q) + pb5(p, q) + pb6(p, q) + pb7(p, q) >= 0) { (void)p; (void)q; return 0; }
