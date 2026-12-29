#include <cerastes.h>
#include <stdint.h>
#include <limits.h>
#define REG32(p, o) (p##_BASE + UINT32_C(o))
#define UART_BASE UINT32_C(0x4000)
#define SAT_ADD(a, b) ((a) > UINT32_MAX - (b) ? UINT32_MAX : (a) + (b))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return SAT_ADD(REG32(UART, 0x10), UINT32_C(1)) == 0x4011;
}
