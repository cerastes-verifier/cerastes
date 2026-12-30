#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

void f(int *p, int c) CERASTES_REQUIRES((c ? cerastes_owns(*p) : cerastes_reads(*p)) && *p == 0) CERASTES_ENSURES(c ? cerastes_owns(*p) : cerastes_reads(*p))
{ if (c) { bump(p); } peek(p); give(p); }
void g(int *p, int c) CERASTES_REQUIRES((c ? cerastes_owns(*p) : true)) CERASTES_ENSURES(c ? cerastes_owns(*p) : true)
{ if (c) { *p = 0; bump(p); peek(p); } }
