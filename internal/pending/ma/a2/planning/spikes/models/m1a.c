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
uint64_t use(uint64_t x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(res, res == x + 1)
{
    return value_barrier_64(x) + 1;
}
