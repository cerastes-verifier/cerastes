#include <cerastes.h>

int main()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef __cpp_coroutines
    return 1;
#else
    return 2;
#endif
}
