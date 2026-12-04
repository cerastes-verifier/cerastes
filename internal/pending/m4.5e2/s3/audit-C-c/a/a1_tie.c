// audit C-c A.1: the tie between two read classes over one root, reflexive relations, concrete arrays. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE bool lt2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] < b[i]; }
CERASTES_PURE bool le3(int i, const int *a, const int *b, const int *c, int n) { return !(0 <= i && i < n) || ((a[i] <= b[i]) == (b[i] < c[i])); }
void s01(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(le2, p, p + 1, n - 1)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void s10(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(le2, p + 1, p, n - 1)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void s12(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(le2, p + 1, p + 2, n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void s20(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(le2, p + 2, p, n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void s11(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(lt2, p + 1, &p[1], n - 1)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void s012(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(le3, p, p + 1, &p[2], n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void s201(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(le3, p + 2, p, p + 1, n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void ok01(void) { int a[3] = {1, 2, 3}; s01(a, 3); }
void ok01e(void) { int a[3] = {2, 2, 2}; s01(a, 3); }
void w01a(void) { int a[3] = {1, 3, 2}; s01(a, 3); /*W*/ }
void w01b(void) { int a[3] = {2, 1, 3}; s01(a, 3); /*W*/ }
void ok10(void) { int a[3] = {3, 2, 1}; s10(a, 3); }
void w10a(void) { int a[3] = {3, 1, 2}; s10(a, 3); /*W*/ }
void w10b(void) { int a[3] = {1, 2, 3}; s10(a, 3); /*W*/ }
void ok12(void) { int a[4] = {9, 1, 2, 3}; s12(a, 4); }
void w12a(void) { int a[4] = {0, 1, 3, 2}; s12(a, 4); /*W*/ }
void w12b(void) { int a[4] = {0, 2, 1, 3}; s12(a, 4); /*W*/ }
void ok20(void) { int a[4] = {5, 6, 3, 4}; s20(a, 4); }
void w20a(void) { int a[4] = {5, 6, 3, 7}; s20(a, 4); /*W*/ }
void w20b(void) { int a[4] = {1, 6, 3, 4}; s20(a, 4); /*W*/ }
void w11(void) { int a[3] = {1, 2, 3}; s11(a, 3); /*W*/ }
void ok012(void) { int a[4] = {1, 2, 3, 4}; s012(a, 4); }
void w012a(void) { int a[4] = {1, 2, 4, 3}; s012(a, 4); /*W*/ }
void w012b(void) { int a[4] = {2, 1, 3, 4}; s012(a, 4); /*W*/ }
void w012c(void) { int a[4] = {1, 3, 2, 4}; s012(a, 4); /*W*/ }
void ok201(void) { int a[4] = {3, 4, 1, 5}; s201(a, 4); }
void w201a(void) { int a[4] = {3, 4, 1, 2}; s201(a, 4); /*W*/ }
void w201b(void) { int a[4] = {4, 3, 1, 5}; s201(a, 4); /*W*/ }
void w201c(void) { int a[4] = {3, 4, 4, 5}; s201(a, 4); /*W*/ }
