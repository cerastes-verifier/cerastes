// audit C-b item 10: pure-application framers against a held range at an offset
#include <cerastes.h>
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
int ok_req(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100 && q == p + 1 && h0(q, n) == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ (void)p; (void)q; (void)n; return 0; }
int w_req_below(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100 && h0(p, n) == 0) /* W L9: reads p[0] */
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ (void)p; (void)n; return 0; }
int w_req_past(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && q == p + 2 && h0(q, n) == 0) /* W L13: reads p[n + 1] */
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ (void)p; (void)q; (void)n; return 0; }
int ok_req_inner(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && q == p + 2 && h0(q, n - 1) == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ (void)p; (void)q; (void)n; return 0; }
int ok_check(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ const int *q = p + 1; CERASTES_CHECK(h0(q, n) == p[1]); return 0; }
int w_check_below(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ CERASTES_CHECK(h0(p, n) == 7 || n >= 1); /* W L27 */
  return 0; }
int w_check_past(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ const int *q = p + 2; CERASTES_CHECK(h0(q, n) == 7 || n >= 1); /* W L32 */
  return 0; }
int ok_keep(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && q == p + 1 && 1 <= n && n <= 100 && 0 <= h0(q, n) && h0(q, n) < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && h0(q, n) + 1 > 0)
{ (void)p; (void)q; (void)n; return 0; }
int w_keep_owns(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && q == p + 1 && 1 <= n && n <= 100 && 0 <= h0(q, n) && h0(q, n) < 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && h0(q, n) + 1 > 0) /* W L40: overflow: the body writes p[1] */
{ (void)q; (void)n; p[1] = 2147483647; return 0; }
int w_keep_below(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns_range(q, 1) && q == p && 1 <= n && n <= 100 && 0 <= h0(q, 1) && h0(q, 1) < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns_range(q, 1) && h0(q, 1) + 1 > 0) /* W L44: overflow: q[0] is p[0], below the reads range, and is written */
{ (void)p; (void)n; q[0] = 2147483647; return 0; }
int ok_inv(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ const int *q = p + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (h0(q, n) == 7 || i >= 0)) CERASTES_DECREASES(n - i) while (i < n) { i++; }
  return 0; }
int w_inv_below(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (h0(p, n) == 7 || i >= 0)) /* W L56 */
  CERASTES_DECREASES(n - i) while (i < n) { i++; }
  return 0; }
int w_inv_owns_write(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100 && p[1] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int *q = p + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && h0(q, n) == 3) /* W L63: not preserved: the body writes p[1] */
  CERASTES_DECREASES(n - i) while (i < n) { p[1] = 4; i++; }
  return 0; }
