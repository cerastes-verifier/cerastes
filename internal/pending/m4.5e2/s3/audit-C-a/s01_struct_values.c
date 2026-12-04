// audit C-a: the value forms, orderings and differences over a pointer to STRUCTURES and a pointer to pointers, in a contract, an invariant and a check. Record each verdict; no exit 3
#include <cerastes.h>
struct P { int x; int y; };
struct P *at(struct P *p, int n, int i)                              // L4-6: r == p + i over structures in an ensures
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{ (void)n; return p + i; }
