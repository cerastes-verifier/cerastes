#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

struct N { int v; struct N *next; };
int sum2(const struct N *h) CERASTES_REQUIRES(cerastes_reads(*h) && (h->next != NULL ? cerastes_reads(*h->next) : true)) CERASTES_ENSURES(r, cerastes_reads(*h) && (h->next != NULL ? cerastes_reads(*h->next) : true) && (r == 0 || r == 1));
int f(const struct N *h) CERASTES_REQUIRES(cerastes_reads(*h) && (h->next != NULL ? cerastes_reads(*h->next) : true)) CERASTES_ENSURES(r, cerastes_reads(*h) && (h->next != NULL ? cerastes_reads(*h->next) : true))
{ return sum2(h) + sum2(h); }
int g(struct N *h) CERASTES_REQUIRES(cerastes_owns(*h) && h->next != NULL && cerastes_owns(*h->next)) CERASTES_ENSURES(r, cerastes_owns(*h))
{ int a = sum2(h); h->next = NULL; return a + sum2(h); }
