#include <stdint.h>
#include <cerastes.h>
// stands for:  CERASTES_ASM_ENSURES(r == a)  __asm__("" : "=r"(r) : "0"(a));
void blk_vb(uint64_t a, uint64_t *o_r CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_r))
    CERASTES_ENSURES(cerastes_owns(*o_r) && *o_r == a);

static inline uint64_t value_barrier_64(uint64_t a)
    CERASTES_ENSURES(res, res == a)
{
    uint64_t r;
    blk_vb(a, &r);
    return r;
}
// OpenSSL's constant_time_select_64 (include/internal/constant_time.h)
static inline uint64_t constant_time_select_64(uint64_t mask, uint64_t a, uint64_t b)
    CERASTES_REQUIRES(mask == 0 || mask == 0xffffffffffffffffULL)
    CERASTES_ENSURES(res, res == (mask != 0 ? a : b))
{
    return (value_barrier_64(mask) & a) | (value_barrier_64(~mask) & b);
}
