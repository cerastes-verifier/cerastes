// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E13), its repaired twin: the member of the last element of the range
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

struct P
{
    int x;
    int y;
};

void sinki(int*)
{
    (void)0;
}

void f(struct P* p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
    (void)n;
    sinki(&p[n - 1].x);
}
