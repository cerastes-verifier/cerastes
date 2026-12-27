#include <stdint.h>
#include <cerastes.h>
// OpenSSL's constant_time_select_64 with the barrier taken out: is the time the bit operations'?
static inline uint64_t constant_time_select_64(uint64_t mask, uint64_t a, uint64_t b)
    CERASTES_REQUIRES(mask == 0 || mask == 0xffffffffffffffffULL)
    CERASTES_ENSURES(res, res == (mask != 0 ? a : b))
{
    return (mask & a) | (~mask & b);
}
