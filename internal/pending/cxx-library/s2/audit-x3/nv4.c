#include <cerastes.h>
#include <stdlib.h>
#define SEC(a, b, ...) b
#define SECOND(...) SEC(__VA_ARGS__, 0, 0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    enum { __leaf__ = 7 };\n    return SECOND(5 __LEAF, 1);
}
