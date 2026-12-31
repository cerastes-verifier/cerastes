#include <cerastes.h>
static const int LK[2] = {1, 2};
/* wrong twin of m9: blk_adv takes the range for writing; the caller only reads it */
void blk_adv(const char **o_s, char *s0, unsigned long n0)
    CERASTES_REQUIRES(cerastes_owns(*o_s) && cerastes_owns_range(s0, n0))
    CERASTES_ENSURES(cerastes_owns(*o_s) && cerastes_owns_range(s0, n0));
void adv(char *s, unsigned long n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n))
    CERASTES_ENSURES(cerastes_reads_range(s, n))
{
  int lc = LK[0]; (void)lc;

    const char *t = s;
    blk_adv(&t, s, n);
}
