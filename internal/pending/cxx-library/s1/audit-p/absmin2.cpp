#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 3)
{
    return __builtin_abs(-3);
}
int main() { return f(); }
