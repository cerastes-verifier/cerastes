#include <cerastes.h>
#include <stddef.h>
void ext(void) CERASTES_ENSURES(1 == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
int two(int a, int b) CERASTES_ENSURES(r, r == a) { return a; }
int *cell(void)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s;
    return &s;
}
int bump(void)
CERASTES_ENSURES(r, r == 1)
{
    int *q = cell();
    *q = 7;
    return 1;
}
int user(void)
{
    int *p = cell();
    *p = 1;
    ext();
    CERASTES_CHECK(*p == 1); // BAD 1
    return 0;
}
int order(void)
{
    int *p = cell();
    *p = 1;
    int v = two(peek(p), bump()); // BAD 2
    return v;
}
int rget(const int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_reads_range(p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0]) { return p[0]; }
int rset(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p, n)) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 3 && p[0] == 3) { p[0] = 3; return 3; }
int order_range(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p, n)) CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
    return two(rget(p, n), rset(p, n)); // BAD 4
}
int order_elem(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p, n)) CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
    return two(p[1], rset(p, n)); // BAD 5
}
typedef int set_t(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p));
int order_ptr(set_t *h, int *p) CERASTES_REQUIRES(h != NULL && cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p))
{
    return two(*p, h(p)); // BAD 6
}
int order_static(void)
{
    return two(bump(), bump()); // BAD 7
}
int order_ok(int *p, int *q) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q))
{
    return two(peek(p), peek(p) < 3 ? 1 : 2) > 0 ? *q : 0; // right
}
#ifndef __CERASTES__
void ext(void) { bump(); }
#endif
int main(void)
{
    return user() + order() - 1;
}
