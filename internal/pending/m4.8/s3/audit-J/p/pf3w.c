#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
struct S { int a[3]; int b[3]; };
int use(const int *w)
    CERASTES_REQUIRES(cerastes_reads_range(w, 2))
    CERASTES_REQUIRES(cerastes_forall(ng, w, 2) || cnt(w, 2) == 2) // cnt's own requires may not hold
    CERASTES_ENSURES(r, cerastes_reads_range(w, 2))
{ return 0; }
int main(void) { int w[2] = {1, -2}; int t = use(w); return t * 0; }
