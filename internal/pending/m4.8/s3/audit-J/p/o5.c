#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }

void g(const int *x, const int *y, const int *w)
    CERASTES_REQUIRES(cerastes_reads(*x) && cerastes_reads(*y) && cerastes_reads_range(w, 2) && x != y)
    CERASTES_REQUIRES(w[0] >= 0)
    CERASTES_ENSURES(cerastes_reads(*x) && cerastes_reads(*y) && cerastes_reads_range(w, 2))
    CERASTES_ENSURES(cerastes_forall(ng, w, 2) || (x < y ? x < y : y < x))
{
}
int main(void) { return 0; }
