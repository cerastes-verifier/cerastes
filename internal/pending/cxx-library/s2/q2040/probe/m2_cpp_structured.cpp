#include <cerastes.h>

int main()
    CERASTES_ENSURES(r, r == 2)
{
#if __cpp_structured_bindings >= 202403L
    return 1;
#else
    return 2;
#endif
}
