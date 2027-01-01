#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { const int a; int b; };
void init(int *p CERASTES_MUST_INIT)
CERASTES_REQUIRES(cerastes_owns(*p))
CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{ *p = 7; }
int u1(void)
{
    struct S u;
    init((int *)&u.a); // BAD 1
    return 0;
}
int u3(void)
{
    struct S u;
    int *q = (int *)&u.a;
    *q = 5; // BAD 3
    return 0;
}
int u4(void)
{
    const int t[2] = {1, 2};
    int *q = (int *)&t[0];
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2) CERASTES_DECREASES(2 - i)
    while (i < 2) { q[i] = 3; i++; } // BAD 4
    return 0;
}
int ok(void)
{
    int x;
    init(&x);
    struct S s = {1, 2};
    init(&s.b);
    CERASTES_CHECK(s.a == 1 && s.b == 7 && x == 7);
    return 0;
}
