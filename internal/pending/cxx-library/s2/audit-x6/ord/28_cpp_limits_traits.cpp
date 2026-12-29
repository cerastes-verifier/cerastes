#include <cerastes.h>
#include <climits>
#include <cstdint>
#define DEFINE_TRAIT(T, tag, mx) struct trait_##tag { int v; static constexpr long max = mx; };
DEFINE_TRAIT(int, i, INT_MAX)
DEFINE_TRAIT(short, s, SHRT_MAX)
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define SCOPE_EXIT(f) const int CAT(guard_, 3) = f
int main()
    CERASTES_ENSURES(r, r == 1)
{
    SCOPE_EXIT(SHRT_MAX);
    return trait_i::max == INT_MAX && guard_3 == 32767;
}
