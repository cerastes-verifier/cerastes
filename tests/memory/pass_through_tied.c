// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E12), its repaired twin: the tie `*pp == cerastes_old(*pp)` in both `ensures`, the way out that the
// Memory page gives for a lent share (question 2342)
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies (measured: S/t0/e12v)
#include <cerastes.h>

void f2(int** pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp))
{
    (void)pp;
}

void ok2(int** pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp))
{
    f2(pp);
}
