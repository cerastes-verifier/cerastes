#include <cerastes.h>
#include <stddef.h>

struct Q { int a[3]; int c; };
struct P { struct Q *q; int v; };
int gq(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(p->q) && p->q != 0)
    CERASTES_ENSURES(r, cerastes_reads(p->q) && r == 1) { (void)p; return 1; }
