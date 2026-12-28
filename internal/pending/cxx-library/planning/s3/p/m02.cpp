#include <cstddef>
#include <cerastes.h>
int f()
    CERASTES_ENSURES(r, r == 2)
{
#if _GLIBCXX_USE_CXX11_ABI
    return 1;
#else
    return 2;
#endif
}
int main() { return f(); }
