#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int f(void) { int *g = get(); int *h = get(); *g = 0; *h = 0; int r = (peek(g) == peek(g)) + (keep(g) == keep(h)); return r; }
int k(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && *p == 0) CERASTES_ENSURES(cerastes_owns(*p)) { int *g = get(); *g = 0; int r = peek(g) == peek(p); int s = (bump(g), peek(g)) == peek(p); put(g); return r + s; }
