// expect: verified
// expect: native-ok
// run-contracts: ok
// An atom over a place that has no value yet: no load, no warning.
#include <cerastes.h>

void init(CERASTES_MUST_INIT int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0)
{
    *p = 0;
}

void init_cpp(CERASTES_MUST_INIT int* const p)
    CERASTES_REQUIRES(cerastes::owns(*p))
    CERASTES_ENSURES(cerastes::owns(*p) && *p == 0)
{
    *p = 0;
}

int main()
{
    int x;
    init(&x);
    int y;
    init_cpp(&y);
    return x + y;
}
