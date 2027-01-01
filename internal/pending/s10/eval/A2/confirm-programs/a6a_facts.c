#include <cerastes.h>
#include <stddef.h>
struct S { int *p; };
enum E { E_A, E_B };
void w1(int c, int *p, int z)
CERASTES_REQUIRES(c ? cerastes_owns(*p) : cerastes_reads(*p))
CERASTES_ENSURES((c ? cerastes_owns(*p) : cerastes_reads(*p)) && (*p == cerastes_old(*p) || 1 / z == 0)) // BAD 1
{ if (c) { *p = 5; } }
void w2(struct S *s, const int *q, int z)
CERASTES_REQUIRES(cerastes_owns(s->p) && cerastes_reads(*s->p) && cerastes_reads(*q))
CERASTES_ENSURES(cerastes_owns(s->p) && cerastes_reads(*s->p) && (*s->p == cerastes_old(*s->p) || 1 / z == 0)) // BAD 2
{ }
void w5(int *p, int n, int *q, int m, int z)
CERASTES_REQUIRES(n >= 0 && m >= 0 && cerastes_owns_range(p, n) && cerastes_owns_range(q, m) && (p != q || 1 / z == 0)) // BAD 4
{ }
void w5b(int *p, int n, int *q, int z)
CERASTES_REQUIRES(n >= 0 && cerastes_owns(*q) && cerastes_owns_range(p, n) && (p != q || 1 / z == 0)) // BAD 5
{ }
void w5c(const int *p, int n, int *q, int z)
CERASTES_REQUIRES(n >= 0 && cerastes_owns(*q) && cerastes_reads_range(p, n) && (p != q || 1 / z == 0)) // BAD 6
{ }
void w6(const int *p, const int *q, int z)
CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && (p != q || 1 / z == 0)) // BAD 7
{ }
void w7(const enum E *e, int z)
CERASTES_REQUIRES(cerastes_reads(*e) && (*e == E_A || *e == E_B || 1 / z == 0)) // BAD 8
{ }
void w8(int c, int *p, int *q, int z)
CERASTES_REQUIRES((c ? cerastes_owns(*p) : 1 == 1) && (c ? 1 == 1 : cerastes_owns(*q)) && (p != q || 1 / z == 0)) // BAD 9
{ }
void w9(int *p, int *q, int z)
CERASTES_REQUIRES((p == NULL || cerastes_owns(*p)) && (q == NULL || cerastes_owns(*q)) && (p != q || 1 / z == 0)) // BAD 10
{ }
int *w10(CERASTES_OWNING int *p, int z)
CERASTES_ENSURES(r, (r == NULL || cerastes_owns(*r)) && (r != p || 1 / z == 0)) // BAD 11
{ return p; }
void ok1(int c, int *p, int z)
CERASTES_REQUIRES(c ? cerastes_owns(*p) : cerastes_reads(*p))
CERASTES_ENSURES((c ? cerastes_owns(*p) : cerastes_reads(*p)) && (c || *p == cerastes_old(*p) || 1 / z == 0))
{ }
void ok2(int *p, int *q, int z)
CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && (p != q || 1 / z == 0))
{ }
