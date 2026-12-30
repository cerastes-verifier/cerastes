#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int g1; int g2 = 3;
void both(void) CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(g2)) CERASTES_ENSURES(cerastes_owns(g1) && cerastes_owns(g2) && g1 == cerastes_old(g1) && g2 == cerastes_old(g2));
int main(void) { bump(&g1); both(); bump(&g2); both(); return (peek(&g1) == 1 && g2 == 4) ? 0 : 1; }
