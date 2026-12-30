// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 2e (E24), its repaired twin: the `requires` takes `*n` before it reads it
// Pre-registered before any run (M4.8 session 1, test-mutator-H-2): verifies
#include <cerastes.h>

void use(const int* a, const int* n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_owns(*n) && *n <= 4)
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_owns(*n))
{
    (void)a;
    (void)n;
}
