#include <cerastes.h>
int *same(int *const p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*r) && *r == 3 && *p == 4);
#ifndef __CERASTES__
int *same(int *const p) { return p; }
#endif
int main(void)
{
    int x = 1;
    int *q = same(&x);
    if (q == &x) { CERASTES_CHECK(x == 7); }
    return 0;
}
