#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define SQ(x) ((x) * (x))
#define BIT(n) (UINT32_C(1) << (n))
#define MASK(n) (UINT64_C(0xffffffffffffffff) >> (64 - (n)))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int a[4] = {0};
    uint32_t b = BIT(3);
    return b == 8 && ARRAY_SIZE(a) == 4;
}
