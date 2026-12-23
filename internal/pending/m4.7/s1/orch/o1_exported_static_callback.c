// expect: verified
// today's binary: a declared-only function may call the exported g back by name; g's static local is then changed
#include <cerastes.h>
void fire(void) CERASTES_REQUIRES(1 == 1);
int g(int x);
int g(int x)
{
    static int n;
    n = x;
    if (x > 0)
    {
        fire();
    }
    CERASTES_CHECK(n == x);
    return 0;
}
