#include <cerastes.h>
static const int LK[2] = {1, 2};
// a pointer-typed in-out through an owned cell: "+S"(s) advanced by n
void blk_adv(const char **o_s, const char *s0, unsigned long n0)
    CERASTES_REQUIRES(cerastes_owns(*o_s) && cerastes_reads_range(s0, n0))
    CERASTES_ENSURES(cerastes_owns(*o_s) && cerastes_reads_range(s0, n0) && *o_s == s0 + n0);
const char *adv(const char *s, unsigned long n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n))
    CERASTES_ENSURES(res, cerastes_reads_range(s, n) && res == s + n)
{
  int lc = LK[0]; (void)lc;

    const char *t = s;
    blk_adv(&t, s, n);
    return t;
}
