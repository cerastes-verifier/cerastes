#include <cerastes.h>
CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
int x4(const int *q)
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(pos_at, q, 4)) /* L4 permission */
{ return 1; } /* L5 postcondition */
