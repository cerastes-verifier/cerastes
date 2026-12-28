#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
union U { int a; unsigned b; };
struct N { int k; struct N *next; int *link; int a[2]; struct P t; char c; unsigned u; union U un; };
CERASTES_PURE bool body(int i, const struct N *p, int n) { return !(0 <= i && i < n) || p[i].un.a > 0; }
void f(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(body, p, n))
{ (void)n; (void)p; }
