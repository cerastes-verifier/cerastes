#include <cerastes.h>
#include <limits.h>
#define E(...) __VA_OPT__(__VA_ARGS__ ## 0)
#define F(x) E(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return F(SHRT_MAX) == 327670;
}
