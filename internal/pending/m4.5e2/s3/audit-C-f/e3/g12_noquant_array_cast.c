// audit C-f g12_noquant_array_cast: control: mv (no quantified clause), (const int *)b
#include <cerastes.h>
CERASTES_PURE int mv(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mv(a, (const int *)b, 3) == -1); return a[0] + b[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mv(a, (const int *)b, 3) == 9); /*W L5*/ return a[0] + b[0]; }
