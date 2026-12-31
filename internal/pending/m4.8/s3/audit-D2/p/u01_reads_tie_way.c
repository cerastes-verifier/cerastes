#include <cerastes.h>
#include <stdlib.h>
#include <string.h>
struct S { int a[4]; int n; };
int twice(struct S *p) CERASTES_REQUIRES(cerastes_reads(p->a) && p->a[0] < 1000 && p->a[0] > -1000) CERASTES_ENSURES(r, cerastes_reads(p->a) && p->a[0] < 1000 && p->a[0] > -1000 && r == p->a[0] + p->a[0]) { return p->a[0] + p->a[0]; }
int same(struct S *p) CERASTES_REQUIRES(cerastes_reads(p->a) && p->a[0] < 1000) CERASTES_ENSURES(r, cerastes_reads(p->a) && r == p->a[0] && p->a[0] < 1000) { return p->a[0]; }
int whole(struct S *p) CERASTES_REQUIRES(cerastes_reads(*p) && p->a[0] < 1000 && p->a[0] > -1000) CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a[0] + p->a[0]) { return p->a[0] + p->a[0]; }
int owned(struct S *p) CERASTES_REQUIRES(cerastes_owns(p->a) && p->a[0] < 1000 && p->a[0] > -1000) CERASTES_ENSURES(r, cerastes_owns(p->a) && r == p->a[0] + p->a[0]) { return p->a[0] + p->a[0]; }
