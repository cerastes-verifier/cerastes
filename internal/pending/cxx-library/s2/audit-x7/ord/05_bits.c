#include <cerastes.h>
#include <stdint.h>
#define BIT(n) (UINT32_C(1) << (n))
#define MASK(hi, lo) (((UINT32_C(1) << ((hi) - (lo) + 1)) - 1) << (lo))
#define REG_FIELD_GET(r, f) (((r) & f##_MASK) >> f##_SHIFT)
#define CTRL_MODE_MASK MASK(5, 4)
#define CTRL_MODE_SHIFT 4
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    uint32_t v = UINT32_C(0x20) | BIT(0);
    return REG_FIELD_GET(v, CTRL_MODE) == 2;
}
