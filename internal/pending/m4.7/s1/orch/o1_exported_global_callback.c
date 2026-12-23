// expect: verified
// the same with a global, which record 0041 item 3 (b) says fire's contract must state
#include <cerastes.h>
int n;
void fire(void) CERASTES_REQUIRES(1 == 1);
int g(int x) CERASTES_REQUIRES(cerastes_owns(n)) CERASTES_ENSURES(cerastes_owns(n));
int g(int x)
{
    n = x;
    if (x > 0)
    {
        fire();
    }
    CERASTES_CHECK(n == x);
    return 0;
}
