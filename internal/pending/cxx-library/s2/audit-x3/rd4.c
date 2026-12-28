#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#pragma push_macro("C2")
#undef C2
#define C2(a, b) a + b
#pragma pop_macro("C2")
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(SHRT_MAX, 0) == 327670;
}
