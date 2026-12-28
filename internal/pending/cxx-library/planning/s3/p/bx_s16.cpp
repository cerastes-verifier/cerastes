#include <string>
#include <cerastes.h>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int f()
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
int main() { return f() - 1; }
