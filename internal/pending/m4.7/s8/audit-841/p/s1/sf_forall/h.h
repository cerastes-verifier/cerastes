#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE static bool atN(int i, const int *p) { return !(0 <= i && i < N) || p[i] == 0; }
void clear(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_forall(atN, p));
