// audit C-c A.1/A.2: an argument offset on one class and a held range at an offset; framing of each class. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void h_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && cerastes_forall(le2, p + 1, p + 2, n - 1)) CERASTES_ENSURES(cerastes_reads_range(p + 1, n)) { (void)p; (void)n; }
void h_below(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && cerastes_forall(le2, p, p + 1, n)) /*W*/
    CERASTES_ENSURES(cerastes_reads_range(p + 1, n)) { (void)p; (void)n; }
void h_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && cerastes_forall(le2, p + 1, p + 2, n)) /*W*/
    CERASTES_ENSURES(cerastes_reads_range(p + 1, n)) { (void)p; (void)n; }
void h1_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 2, n) && 1 <= n && n <= 100 && cerastes_forall(nonneg, p + 2, n)) CERASTES_ENSURES(cerastes_reads_range(p + 2, n)) { (void)p; (void)n; }
void h1_below(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 2, n) && 1 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n)) /*W*/
    CERASTES_ENSURES(cerastes_reads_range(p + 2, n)) { (void)p; (void)n; }
void h1_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 2, n) && 1 <= n && n <= 100 && cerastes_forall(nonneg, p + 3, n)) /*W*/
    CERASTES_ENSURES(cerastes_reads_range(p + 2, n)) { (void)p; (void)n; }
void h1_var(const int *p, int n, int k) CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 1 <= k && k <= 100 && 1 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n)) /*W*/
    CERASTES_ENSURES(cerastes_reads_range(p + k, n)) { (void)p; (void)n; (void)k; }
void h1_var_ok(const int *p, int n, int k) CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && k <= 1 && 2 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(cerastes_reads_range(p + k, n)) { (void)p; (void)n; (void)k; }
void use_h_ok(void) { int a[4] = {9, 1, 2, 3}; h_ok(a, 3); }
void use_h_w(void) { int a[4] = {0, 1, 3, 2}; h_ok(a, 3); /*W*/ }
void use_h1(void) { int a[4] = {-1, -1, 2, 3}; h1_ok(a, 2); }
void use_h1_w(void) { int a[4] = {1, 1, 2, -3}; h1_ok(a, 2); /*W*/ }
void use_h1_short(void) { int a[4] = {1, 1, 2, 3}; h1_ok(a, 3); /*W*/ }
