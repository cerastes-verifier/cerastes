// audit C-a: the value forms over a pointer to pointers (verifies; the twin line fails)
#include <cerastes.h>
int **at(int **pp, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(pp, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(pp, n) && r == pp + i && pp <= r && r - pp == i)
{ (void)n; return pp + i; }
int **at_wrong(int **pp, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(pp, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(pp, n) && r == pp + i)
{ (void)n; return pp + i + 1; }                                      // L10 must fail: postcondition
