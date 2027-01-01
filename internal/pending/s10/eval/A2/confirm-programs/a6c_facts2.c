#include <cerastes.h>
#include <stddef.h>
enum E { E_A, E_B };
struct K { const int k; int m; };
struct KO { const int k; };
int w7(const enum E *e, int z)
CERASTES_REQUIRES(cerastes_reads(*e) && (*e == E_A || *e == E_B || 1 / z == 0))
CERASTES_ENSURES(r, cerastes_reads(*e) && r <= 1)
{ return *e == E_A ? 0 : *e == E_B ? 1 : 1 / z; }
int store(int v)
CERASTES_REQUIRES(0 <= v && v < 10)
{
    enum E x = (enum E)v; // BAD 1
    return w7(&x, 0);
}
CERASTES_PURE bool zero(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
CERASTES_PURE bool pos(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void e3(int c, int *p, int n, int z)
CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p, n))
CERASTES_REQUIRES(cerastes_forall(zero, p, n))
CERASTES_ENSURES(cerastes_owns_range(p, n))
CERASTES_ENSURES(cerastes_forall(pos, p, n))
CERASTES_ENSURES(p[1] == 0 || 1 / z == 0) // BAD 4
{ if (c) { p[1] = 3; } }
void e4(const int *p, int n, const int *q, int z)
CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(p, n) && cerastes_reads(*q))
CERASTES_REQUIRES(cerastes_forall(zero, p, n))
CERASTES_REQUIRES(q != p || *q == 0 || 1 / z == 0) // BAD 5
{ }
void k1(struct K *p, struct K *q, int z)
CERASTES_REQUIRES(cerastes_owns(p->k) && cerastes_owns(q->k) && (p != q || 1 / z == 0)) // ? 6
{ }
void k2(struct KO *p, struct KO *q, int z)
CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && (p != q || 1 / z == 0)) // ? 7
{ }
void k3(struct KO *p, const struct KO *q, int z)
CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(*q) && (p != q || 1 / z == 0)) // ? 8
{ }
struct KO *k4(struct KO *p, int z)
CERASTES_REQUIRES(cerastes_owns(*p))
CERASTES_ENSURES(r, cerastes_owns(*r) && (r != p || 1 / z == 0)) // BAD 9
{ return p; }
int kmain(void)
{
    struct KO a = {1};
    k2(&a, &a, 0); // BAD 10
    return 0;
}
int kmain3(void)
{
    struct KO a = {1};
    k3(&a, &a, 0); // BAD 11
    return 0;
}
