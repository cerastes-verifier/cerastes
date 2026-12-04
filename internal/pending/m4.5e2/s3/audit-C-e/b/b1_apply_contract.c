// audit C-c A.3: a pure application at an offset in a contract: value, frame, callers. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
CERASTES_PURE int rd0(const int *a) CERASTES_REQUIRES(cerastes_reads(*a)) { return *a; }
int v1(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == first(p + 1, n - 1)) { (void)n; return p[1]; }
int v1w0(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == first(p + 1, n - 1)) { (void)n; return p[0]; /*W*/ }
int v1w2(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == first(&p[1], n - 1)) { (void)n; return p[2]; /*W*/ }
int v2(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == lastof(p + 1, n - 1)) { return p[n - 1]; }
int v2w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == lastof(p + 1, n - 1)) { return p[n - 2]; /*W*/ }
int v3(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == rd0(p + 2)) { (void)n; return p[2]; }
int v3w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == rd0(&p[2])) { (void)n; return p[1]; /*W*/ }
int f_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && first(p + 1, n) == 0) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int f_past2(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && lastof(p + 2, n - 1) == r) /*W*/
{ (void)p; (void)n; return 0; }
int f_cell_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && rd0(p + 3) == 0) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int h_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && first(p + 1, n) == 0 && lastof(p + 2, n - 1) == 0) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n)) { (void)p; (void)n; return 0; }
int h_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && first(p + 2, n) == 0) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n)) { (void)p; (void)n; return 0; }
int h_below(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 2, n) && 2 <= n && n <= 100 && first(p + 1, n) == 0) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p + 2, n)) { (void)p; (void)n; return 0; }
int h_null(const int *p) CERASTES_REQUIRES(rd0(p + 1) == 0) /*W*/
{ (void)p; return 0; }
int use_v1(void) { int a[3] = {1, 2, 3}; int r = v1(a, 3); CERASTES_CHECK(r == 2); return r; }
int use_v1w(void) { int a[3] = {1, 2, 3}; int r = v1(a, 3); CERASTES_CHECK(r == 1); /*W*/
  return r; }
int use_v2(void) { int a[3] = {1, 2, 3}; int r = v2(a, 3); CERASTES_CHECK(r == 3); return r; }
int use_v2d(void) { int a[4] = {1, 2, 3, 4}; int r = v1(a + 1, 3); CERASTES_CHECK(r == 3); return r; }
int use_v2dw(void) { int a[4] = {1, 2, 3, 4}; int r = v1(a + 1, 3); CERASTES_CHECK(r == 2); /*W*/
  return r; }
int use_h(void) { int a[4] = {9, 0, 5, 0}; return h_ok(a, 3); }
int use_hw1(void) { int a[4] = {0, 5, 5, 0}; return h_ok(a, 3); /*W*/ }
int use_hw2(void) { int a[4] = {9, 0, 0, 5}; return h_ok(a, 3); /*W*/ }
