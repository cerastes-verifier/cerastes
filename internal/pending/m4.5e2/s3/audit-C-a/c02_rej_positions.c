// audit C-a item 6: positions that must still be rejected, each at its C line
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
int g[8];
CERASTES_PURE int sum_to(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) CERASTES_DECREASES(n) { return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1]; }
CERASTES_PURE bool nonneg(const int *a, int i) { return a[i] >= 0; }

void r01(int *p, int i) CERASTES_REQUIRES(cerastes_live(p + i)) { (void)p; }                                   // L9 live of an offset pointer
void r02(int *p, int i) CERASTES_REQUIRES(cerastes_live(&p[i])) { (void)p; }                                   // L10
void r03(int *p, int i) CERASTES_REQUIRES(cerastes_live(p[i])) { (void)p; }                                    // L11
void r04(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p - k, n)) { (void)p; }                   // L12
void r05(int *p, int i) CERASTES_REQUIRES(cerastes_owns(*(p - i))) { (void)p; }                                // L13
void r06(int *p, int i) CERASTES_REQUIRES(cerastes_reads(*(p - i))) { (void)p; }                               // L14
int r07(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q) CERASTES_DECREASES(q - p) { (void)p; (void)q; return 0; }   // L15 a function's decreases
int r08(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_DECREASES(p + n == q ? 1 : 2) { (void)p; (void)q; return 0; } // L16
int r09(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_DECREASES(p < q ? 1 : 2) { (void)p; (void)q; return 0; }   // L17
int r10(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) {
  int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i)
  CERASTES_DECREASES(n - (q - p))                                                                              // L21 a loop's measure
  while (i < n) { q++; i++; }
  return 0;
}
int r11(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) {
  int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i)
  CERASTES_DECREASES(q < p + n ? n - i : 0)                                                                    // L28 a loop's measure: ordering and p + n
  while (i < n) { q++; i++; }
  return 0;
}
// (dropped: cerastes_old of a non-lvalue is front-end error #158)
// (dropped: cerastes_old of a non-lvalue is front-end error #158)
// (dropped: cerastes_old of a non-lvalue is front-end error #158)
void r15(int *p, int *q) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p, q - p)) { (void)p; (void)q; }                                            // L35 count
void r16(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && p <= q && p[q - p] == 0) { (void)p; (void)q; }                      // L36 index
void r17(int *p, int *q, int n) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p + (q - p), n)) { (void)p; (void)q; }                             // L37 offset
void r18(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && p[p < q] == 0) { (void)p; (void)q; }                                // L38 index: ordering
void r19(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(p + 1 == q) ? 1 : 2] == 0) { (void)p; (void)q; }        // L39 index: p + 1
void r20(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(&p[1] == q) ? 1 : 2] == 0) { (void)p; (void)q; }        // L40 index: &p[1] (Subscript form: is it refused?)
void r21(int *p, int *q, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, (&p[1] == q) ? 1 : 2)) { (void)p; (void)q; }                      // L41 count: &p[1]
void r22(int *p, int *q, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, (p + 1 == q) ? 1 : 2)) { (void)p; (void)q; }                      // L42 count: p + 1
void r23(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && *(p + 1) == 0) { (void)p; }                                         // L43 a read through p + 1
void r24(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_ENSURES(cerastes_owns_range(p, n) && *(p + 1) == cerastes_old(*(p + 1))) { (void)p; }  // L44
void r25(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && (p + 1)->x == 0) { (void)p; }                                 // L45
void r26(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && *(1 + p) == 0) { (void)p; }                                         // L46
void r27(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) {
  int *q = p + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && *(q + 1) == 0)                                                 // L49 a read through q + 1 in an invariant
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
}
void r28(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) {
  int *q = p + 2; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && *(q - 1) == 0)                                                 // L55
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
}
void r29(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p + 1) { (void)p; }                                                 // L59 truth test
void r30(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p + 1 != NULL) { (void)p; }                                         // L60 null test
void r31(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p < NULL) { (void)p; }                                              // L61 ordering against NULL
void r32(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p - (int *)NULL == 0) { (void)p; }                                  // L62 difference with NULL
void r33(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && cerastes_owns_block(p + 1)) { (void)p; }                            // L63 owns_block of p + 1
void r34(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p + 1 == p + 1) { (void)p; }                                        // L64 self comparison
void r35(int *p, void *v, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && (void *)(p + 1) != v) { (void)p; (void)v; }                // L65 a cast of the value form
void r36(int *p, long *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && (long *)p < q) { (void)p; (void)q; }                       // L66 ordering of cast pointers
void r37(void *p, void *q) CERASTES_REQUIRES(p < q) { (void)p; (void)q; }                                                                           // L67 void* ordering
void r38(int (*m)[3], int (*k)[3], int n) CERASTES_REQUIRES(cerastes_owns_range(m, n) && m <= k) { (void)m; (void)k; }                              // L68 row pointers ordered
void r39(int (*m)[3], int (*k)[3], int n) CERASTES_REQUIRES(cerastes_owns_range(m, n) && k - m == 1) { (void)m; (void)k; }                          // L69 row pointer difference
