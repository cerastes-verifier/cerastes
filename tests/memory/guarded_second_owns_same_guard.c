// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E11), its repaired twin: the `ensures` atom stands under the guard of its `requires` partner
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

void f(int* p, int* q, int c)
    CERASTES_REQUIRES(cerastes_owns(*p) && (c == 0 || cerastes_owns(*q)))
    CERASTES_ENSURES(cerastes_owns(*p) && (c == 0 || cerastes_owns(*q)))
{
    *p = 0;
    if (c != 0)
    {
        *q = 1;
    }
}
