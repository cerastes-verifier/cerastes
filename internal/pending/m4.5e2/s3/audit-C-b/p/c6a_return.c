// audit C-b item 6: the return side and f__wf of a range atom at an offset
#include <cerastes.h>
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
void w_gives_first(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ take1(&p[k]);
} /* W L8 */
void w_gives_last(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ take1(&p[k + n - 1]);
} /* W L13 */
int w_ens_below(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && p[0] == 0) /* W L16: the contract reads p[0] */
{ (void)p; (void)n; return 0; }
int w_ens_past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && p[n + 1] == 0) /* W L20 */
{ (void)p; (void)n; return 0; }
int ok_ens_last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && p[n] == cerastes_old(p[n]) && p[1] == cerastes_old(p[1]))
{ (void)p; (void)n; return 0; }
void w_req_below(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100 && p[0] == 0) /* W L27 */
{ (void)p; (void)n; }
void ok_old(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 100 && p[1] < 100)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == cerastes_old(p[1]) + 1)
{ (void)n; p[1] = p[1] + 1; }
void w_old(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 100 && p[n] < 100)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == cerastes_old(p[1]) + 1)
{ p[n] = p[n] + 1;
} /* W L37 postcondition */
int rdk(const int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100 && p[k] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + k, n) && r == p[k] + 1 && p[k + n - 1] == cerastes_old(p[k + n - 1]))
{ (void)n; return p[k] + 1; }
int ok_use_rdk(void) { int a[4] = {1, 2, 3, 4}; int x = rdk(a, 1, 3); CERASTES_CHECK(x == 3 && a[3] == 4); return x; }
int w_use_rdk(void) { int a[4] = {1, 2, 3, 4}; int x = rdk(a, 1, 3);
  CERASTES_CHECK(x == 2); /* W L44 */
  return x; }
// a cell atom beside a reads range at an offset, the tie of the ensures' overflow row (M6's subject): q == p, so p[0] is q's cell, not a cell of the reads range
int w_tie_below(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && q == p && 1 <= n && n <= 100 && *q < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_owns(*q) && *q + 1 > 0) /* W L49: overflow: *q was written */
{ (void)p; (void)n; *q = 2147483647; return 0; }
int ok_tie_inside(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 100 && p[n] < 100 && p[1] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && p[n] + 1 > 0 && p[1] + 1 > 0)
{ (void)p; (void)n; return 0; }
