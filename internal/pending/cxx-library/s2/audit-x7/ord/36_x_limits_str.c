#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#define TYPES(X) X(u8, uint8_t, UINT8_MAX) X(u16, uint16_t, UINT16_MAX) X(u32, uint32_t, UINT32_MAX)
#define DECL_MAX(s, t, m) static t s##_max(void) CERASTES_ENSURES(r, r == m) { return m; }
TYPES(DECL_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return u8_max() == 255;
}
