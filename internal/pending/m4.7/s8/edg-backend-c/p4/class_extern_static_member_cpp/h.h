#include <cerastes.h>
#include <stddef.h>
struct C { static inline int x = 0; int pad; };
int *where()
    CERASTES_ENSURES(r, r == &C::x);
