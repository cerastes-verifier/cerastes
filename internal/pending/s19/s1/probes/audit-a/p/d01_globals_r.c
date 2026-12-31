#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int a; int b; struct S { int x; int y; } s; const int kc = 4;
void two(void) CERASTES_REQUIRES(cerastes_owns(a) && cerastes_owns(b)) CERASTES_ENSURES(cerastes_owns(a) && cerastes_owns(b));
void mem(void) CERASTES_REQUIRES(cerastes_owns(s.x) && cerastes_reads(s.y) && cerastes_reads(a)) CERASTES_ENSURES(cerastes_owns(s.x) && cerastes_reads(s.y) && cerastes_reads(a));
void f(void) CERASTES_REQUIRES(cerastes_owns(a) && cerastes_owns(b) && cerastes_owns(s))
             CERASTES_ENSURES(cerastes_owns(a) && cerastes_owns(b) && cerastes_owns(s))
{ two(); mem(); two(); mem(); peek(&kc); }
