#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return P(SHRT_MAX) == 327670;
}
