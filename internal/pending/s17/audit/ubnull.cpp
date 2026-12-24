#include <cerastes.h>
struct rec { int pad; int v; };
int f(int* const n, rec* const r)
    CERASTES_REQUIRES(cerastes_owns(*n) && *n == 0 && r == nullptr)
    CERASTES_ENSURES(cerastes_owns(*n) && *n == cerastes_old(*n))
    CERASTES_ENSURES(cerastes_old(*n) > 1 ? cerastes::owns(r->v) : r == nullptr)
{ (void)n; (void)r; return 0; }
int main() { int n = 0; return f(&n, nullptr); }
