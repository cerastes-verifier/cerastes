// audit C-f a10_req_trailing_bare: rq(a, b, 3): a bare array for it
#include <cerastes.h>
CERASTES_PURE bool pe(int i, const int *a, const int *u, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0 || u == a; }
CERASTES_PURE int rq(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(pe, a, u, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(rq(a, b, 3) == -1); return a[0] + b[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(rq(a, b, 3) == 9); /*W L6*/ return a[0] + b[0]; }
