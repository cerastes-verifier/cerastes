// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E13), its repaired twin: the last element of the range
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

struct P
{
    int x;
    int y;
};

int* f(struct P* p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
    return &p[2].x;
}
