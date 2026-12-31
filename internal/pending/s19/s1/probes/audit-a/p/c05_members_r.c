#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

struct S { int a; int b; };
void two(int *x, int *y) CERASTES_REQUIRES(cerastes_owns(*x) && cerastes_owns(*y)) CERASTES_ENSURES(cerastes_owns(*x) && cerastes_owns(*y));
void f(struct S *s) CERASTES_REQUIRES(cerastes_reads(s->a) && cerastes_owns(s->b) && s->b == 0) CERASTES_ENSURES(cerastes_reads(s->a) && cerastes_owns(s->b))
{ peek(&s->a); bump(&s->b); int *q = &s->b; bump(q); peek(q); }
void g(struct S *s) CERASTES_REQUIRES(cerastes_owns(s->a) && cerastes_owns(s->b)) CERASTES_ENSURES(cerastes_owns(s->a) && cerastes_owns(s->b))
{ two(&s->a, &s->b); two(&s->b, &s->a); }
void k(struct S *s) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s))
{ two(&s->a, &s->b); g(s); two(&s->b, &s->a); }
