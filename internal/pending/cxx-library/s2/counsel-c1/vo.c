#include <cerastes.h>
#include <limits.h>
#define VO(x, ...) x ## __VA_OPT__(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return VO(1, SHRT_MAX) == 132767;
}
