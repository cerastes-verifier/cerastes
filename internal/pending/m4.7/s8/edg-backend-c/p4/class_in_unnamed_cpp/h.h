#include <cerastes.h>
#include <stddef.h>
namespace { struct C { static int x; int pad; }; int C::x; }
int *where()
    CERASTES_ENSURES(r, r == &C::x);
