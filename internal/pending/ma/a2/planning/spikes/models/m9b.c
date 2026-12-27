#include <cerastes.h>
// a pointer-typed output by value: any pointer, then a call whose ensures names it
const char *any_p(int k)
    CERASTES_REQUIRES(k == 0);
void blk_adv2(const char *s_new, const char *s0, unsigned long n0)
    CERASTES_REQUIRES(cerastes_reads_range(s0, n0))
    CERASTES_ENSURES(cerastes_reads_range(s0, n0) && s_new == s0 + n0);
const char *adv(const char *s, unsigned long n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n))
    CERASTES_ENSURES(res, cerastes_reads_range(s, n) && res == s + n)
{
    const char *t = any_p(0);
    blk_adv2(t, s, n);
    return t;
}
