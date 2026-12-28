#include <cerastes.h>
#include <limits.h>
#undef INT_MAX
#define INT_MAX 100
int clamp(unsigned v)
    CERASTES_ENSURES(r, r >= 0 && r <= 100)
{
    return v > INT_MAX ? INT_MAX : (int)v;
}
int main(void)
    CERASTES_ENSURES(r, r == 7)
{
    unsigned v = UINT_MAX;
    return v == 4294967295u ? 7 : 8;
}
