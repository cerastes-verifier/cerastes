#include <cerastes.h>
#include <stddef.h>
struct R { int *a; int *b; };
struct R both(void)
CERASTES_ENSURES(r, cerastes_owns(*r.a) && cerastes_owns(*r.b))
{
    static int s;
    struct R r = {&s, &s}; // BAD 1 or 2
    return r;
}
int use_both(void)
{
    struct R r = both();
    *r.a = 1;
    *r.b = 2;
    CERASTES_CHECK(*r.a == 1); // BAD 2
    return 0;
}
int *dup(int *p)
CERASTES_REQUIRES(cerastes_owns(*p))
CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*r))
{ return p; }
int use_dup(void)
{
    int x = 1;
    const int *q = dup(&x);
    x = 5; // BAD 3
    CERASTES_CHECK(*q == 1); // BAD 4
    return 0;
}
struct R mix(CERASTES_OWNING int *p, int *q)
CERASTES_REQUIRES(p != NULL && cerastes_owns(*q))
CERASTES_ENSURES(r, cerastes_owns(*r.a) && cerastes_owns(*r.b) && r.a == p && r.b == q)
{
    struct R r = {p, q};
    return r;
}
int use_mix(void)
{
    int x = 1;
    int y = 2;
    struct R r = mix(&x, &y);
    *r.a = 3;
    *r.b = 4;
    CERASTES_CHECK(x == 3 && y == 4);
    CERASTES_CHECK(x == 4); // BAD 5
    return 0;
}
int use_mix_same(void)
{
    int x = 1;
    struct R r = mix(&x, &x); // BAD 6
    *r.a = 3;
    CERASTES_CHECK(*r.b == 4);
    return 0;
}
