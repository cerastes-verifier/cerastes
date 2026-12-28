#include <cmath>
#undef NULL
#include <stdlib.h>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1)
{
#ifdef NULL
    return 1;
#else
    return 2;
#endif
}
int main() { return f(); }
