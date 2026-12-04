// audit C-b item 7: loops over a range atom at an offset
#include <cerastes.h>
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
int peek1(const int *q) CERASTES_REQUIRES(cerastes_reads(*q));
void ok_fill(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[k + i] = i; i++; } }
void w_k_before(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 1000 && 1 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ int i = 0; k = k - 1;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[k + i] = i; /* W L15: at i == 0 this is one below the range */
    i++; } }
void w_k_in_body(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 1000 && 2 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= k && k <= 1000) CERASTES_DECREASES(n - i) while (i < n) {
    p[k] = i; /* W L22: k moves below (and stays unknown) */
    k = k - (k > 0 ? 1 : 0); i++; } }
void w_n_before(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 1 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ int i = 0; n = n + 1;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[k + i] = i; /* W L29: the last write is one past the range */
    i++; } }
int w_keep_value(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 2 <= n && n <= 1000 && p[k] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[k + i] = 0; i++; }
  CERASTES_CHECK(p[k] == 5); /* W L36: the loop wrote it */
  return 0; }
int w_keep_last(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 2 <= n && n <= 1000 && p[k + n - 1] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[k + i] = 0; i++; }
  CERASTES_CHECK(p[k + n - 1] == 5); /* W L43 */
  return 0; }
int ok_reads_keep(const int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && k <= 1000 && 2 <= n && n <= 1000 && p[k] == 5 && p[k + n - 1] == 6)
    CERASTES_ENSURES(r, cerastes_reads_range(p + k, n))
{ int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { if (p[k + i] == 0) { s++; } i++; }
  CERASTES_CHECK(p[k] == 5 && p[k + n - 1] == 6);
  return s; }
void w_callee_keeps(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 1 <= n && n <= 1000)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { /* W L54: an iteration ends without p[k + i] */
    take1(&p[k + i]); i++; } }
void w_inv_reads_below(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (p[0] == 7 || i >= 0)) /* W L60 */
  CERASTES_DECREASES(n - i) while (i < n) { p[1 + i] = i; i++; } }
void w_inv_reads_past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (p[n + 1] == 7 || i >= 0)) /* W L66 */
  CERASTES_DECREASES(n - i) while (i < n) { p[1 + i] = i; i++; } }
void ok_inv_reads_edges(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[n] == n - 1)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || p[i] == i - 1) && (p[1] == 7 || i >= 0) && (p[n] == 7 || i >= 0))
  CERASTES_DECREASES(n - i) while (i < n) { p[1 + i] = i; i++; } }
void w_p_assigned(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{ int i = 0; p = p + 1;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[i + 1] = i; /* W L79: p moved: p[n] of the new p is one past the range (Part D: refused or right) */
    i++; } }
