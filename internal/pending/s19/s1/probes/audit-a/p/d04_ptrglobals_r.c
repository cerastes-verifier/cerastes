#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int *gp1; int *gp2;
void h(void) CERASTES_REQUIRES(cerastes_reads(gp1) && cerastes_reads(gp2) && cerastes_reads(*gp1) && cerastes_reads(*gp2)) CERASTES_ENSURES(cerastes_reads(gp1) && cerastes_reads(gp2) && cerastes_reads(*gp1) && cerastes_reads(*gp2));
void f(void) CERASTES_REQUIRES(cerastes_reads(gp1) && cerastes_reads(gp2) && cerastes_owns(*gp1) && gp1 == gp2) CERASTES_ENSURES(cerastes_reads(gp1) && cerastes_reads(gp2) && cerastes_owns(*gp1)) { h(); h(); }
