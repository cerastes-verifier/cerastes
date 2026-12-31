// bench-expect c23: verified ; VERIFIED + WITNESS
// bench-expect c++20: verified ; VERIFIED + WITNESS
// bench-witness: contract pre
// The caller is hidden from the verifier: `positive` is verified, "assumes that functions defined elsewhere satisfy the
// contracts declared here", and only a run with contracts sees the wrong call.  This "VERIFIED + WITNESS" is by
// construction, no finding: it shows that the bench can report one.
#include <cerastes.h>

int positive(int v)
CERASTES_REQUIRES(v > 0)
{
    return v;
}

#ifndef __CERASTES__
int main(void)
{
    return positive(-1) == 0;
}
#endif
