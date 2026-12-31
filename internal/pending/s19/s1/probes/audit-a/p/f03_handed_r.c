#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int *wrap(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { int *g = get(); give(g); return g; }
void use(void) { int *w = wrap(); give(w); int *v = wrap(); give(v); give(w); put(w); put(v); }
void par(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { int *o = p; p = get(); give(p); put(p); give(o); }
int rng(const int *p, int n) CERASTES_REQUIRES(n >= 2 && cerastes_reads_range(p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ const int *q = p + 1; return peek(q) == peek(&p[1]); }
