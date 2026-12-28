#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };

struct N { int k; struct N *next; int *link; int a[2]; struct P t; char c; unsigned u; int (*fp)(int); };
CERASTES_PURE bool body(int i, const struct N *p, int n) { return !(0 <= i && i < n) || p[i].fp == NULL; }
void f(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(body, p, n))
{ (void)n; (void)p; }
