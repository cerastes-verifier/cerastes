#include <cerastes.h>
#include <stddef.h>
struct R { int *a; int *b; };
typedef int *k1_t(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && r == p); // L4
struct R t1(CERASTES_OWNING int *p) CERASTES_ENSURES(r, cerastes_owns(*r.a) && r.a == p); // L5
struct R t2(void) CERASTES_ENSURES(r, cerastes_owns(*r.a) && cerastes_owns(*r.b) && r.a == r.b); // L6
int *t3(CERASTES_OWNING int *p) CERASTES_ENSURES(r, r == NULL || (cerastes_owns(*r) && r == p)); // L7
int *t4(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_owns(*r) && r == p); // L8
int **t5(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && cerastes_owns(**r) && *r == p); // L9
int *t6(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && r == p); // L10 right: accepted
int run(k1_t *h, int *x)
CERASTES_REQUIRES(h != NULL && cerastes_owns(*x))
CERASTES_ENSURES(cerastes_owns(*x))
{
    int *q = h(x);
    CERASTES_CHECK(1 == 2); // L16
    return 0;
}
int main(void)
{
    int x = 1;
    t1(&x); t2(); t3(&x); t4(&x); t5(&x); t6(&x);
    CERASTES_CHECK(1 == 2); // L23
    return 0;
}
