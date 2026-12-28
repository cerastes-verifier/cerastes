#include <stdint.h>
#include <cerastes.h>
// the contract says nothing about r: the caller's claim must fail
void blk_any(uint64_t a, uint64_t *o_r CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_r))
    CERASTES_ENSURES(cerastes_owns(*o_r));

uint64_t f(uint64_t a)
    CERASTES_ENSURES(res, res == a)
{
    uint64_t r = a;
    blk_any(a, &r);
    return r;
}
