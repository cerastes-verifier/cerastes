#include <cerastes.h>
#include <stdint.h>
#include <endian.h>
#define SWAP16(x) ((uint16_t)((((x) & 0xffu) << 8) | (((x) >> 8) & 0xffu)))
#if __BYTE_ORDER == __LITTLE_ENDIAN
#define CPU_TO_BE16(x) SWAP16(x)
#else
#define CPU_TO_BE16(x) (x)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CPU_TO_BE16(0x0100u) == 1;
}
