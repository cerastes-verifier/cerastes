#include <cstdlib>
#include <cerastes.h>
int f(int x) CERASTES_ENSURES(r, r >= 0)
{
    return __builtin_abs(x);
}
int main() { return f(-3) == 3 ? 0 : 1; }
