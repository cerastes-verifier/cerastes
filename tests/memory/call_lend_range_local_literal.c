// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 3 (E19) in a function that holds a string literal: a call that lends a read range together with the address of a local stays named (two places)
// Pre-registered from record 0086 item 3 (S19, the repair of `unname_gapped_lends`), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
void blk_adv(const char **o_s, const char *s0, unsigned long n0)
    CERASTES_REQUIRES(cerastes_owns(*o_s) && cerastes_reads_range(s0, n0))
    CERASTES_ENSURES(cerastes_owns(*o_s) && cerastes_reads_range(s0, n0) && *o_s == s0 + n0);
const char *adv(const char *s, unsigned long n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n))
    CERASTES_ENSURES(res, cerastes_reads_range(s, n) && res == s + n)
{
  (void)"x"[0];
  const char *t = s;
  blk_adv(&t, s, n);
  return t;
}
