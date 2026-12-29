#include <cerastes.h>
#ifdef __cpp_constexpr
#define MY_CONSTEXPR constexpr
#else
#define MY_CONSTEXPR const
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    MY_CONSTEXPR int v = 1;
    return v;
}
