#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

void many(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*q));
struct T { int a; int b; int c; };
int rd3(const struct T *t) CERASTES_REQUIRES(cerastes_reads(*t)) CERASTES_ENSURES(r, cerastes_reads(*t) && r == t->a);
int kp3(const struct T *t) CERASTES_REQUIRES(cerastes_reads(*t)) CERASTES_ENSURES(r, r == 0 || r == 1);
void f(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { keep(p); peek(p); keep(p); peek(p); many(p, p); }
void g(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { many(p, p); many(p, p); bump(p); many(p, p); }
void g2(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*q)) { many(p, q); many(q, p); peek(p); many(p, p); }
void inner(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p)) { peek(p); peek(p); }
void outer(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p)) { inner(p); inner(p); }
int in3(const struct T *t) CERASTES_REQUIRES(cerastes_reads(*t)) CERASTES_ENSURES(r, cerastes_reads(*t)) { return rd3(t) == rd3(t); }
int out3(const struct T *t) CERASTES_REQUIRES(cerastes_reads(*t)) CERASTES_ENSURES(r, cerastes_reads(*t)) { in3(t); kp3(t); return in3(t) + peek(&t->b) ; }
