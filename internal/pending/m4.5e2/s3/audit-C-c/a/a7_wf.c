// audit C-c A.2: f__wf's rows and ties for a quantifier at an offset. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
CERASTES_PURE bool gt0(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
int t_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1) && p[1] + 1 > -2147483647 && p[n - 1] + 1 > -2147483647)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int t_below(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1) && p[0] + 1 > -2147483647) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int t_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 2) && p[n - 1] + 1 > -2147483647) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int t_sub(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 2, n - 2) && *(p + 2) + 1 > -2147483647 && *(p + 1) + 1 > -2147483647) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int k_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_forall(lt100, p + 1, n - 1) && p[1] + 1 <= 100) { (void)p; (void)n; return 0; }
int k_owns(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[1] + 1 > -2147483647) /*W*/
{ (void)n; p[1] = 2147483647; return 0; }
int k_owns_post(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_forall(lt100, p + 1, n - 1)) /*W*/
{ (void)n; p[1] = 2147483647; return 0; }
int k_owns_keep(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_forall(lt100, p + 1, n - 1))
{ (void)n; p[0] = 2147483647; return 0; }
int k_split(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, 1) && cerastes_owns_range(q, n) && q == p + 1 && 1 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 1) && cerastes_owns_range(q, n) && cerastes_forall(lt100, p + 1, n)) /*W*/
{ (void)p; (void)n; q[0] = 500; return 0; }
int k_split_ok(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, 1) && cerastes_owns_range(q, n) && q == p + 1 && 1 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 1) && cerastes_owns_range(q, n) && cerastes_forall(lt100, p + 1, n))
{ (void)p; (void)n; q[0] = 50; return 0; }
int k_split_ens(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, 1) && cerastes_owns_range(q, n) && q == p + 1 && 1 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 1) && cerastes_owns_range(q, n) && q[0] + 1 > -2147483647) /*W*/
{ (void)p; (void)n; q[0] = 2147483647; return 0; }
void fill(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(gt0, p + 1, n - 1));
int use_fill(void) { int a[3] = {0, 0, 0}; fill(a, 3); CERASTES_CHECK(a[1] > 0); CERASTES_CHECK(a[2] > 0); return a[0]; }
int use_fill_w(void) { int a[3] = {0, 0, 0}; fill(a, 3); CERASTES_CHECK(a[0] > 0); /*W*/
  return a[0]; }
