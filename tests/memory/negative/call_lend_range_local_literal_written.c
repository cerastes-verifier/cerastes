// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/call_lend_range_local_literal.c
// Pins: record 0086 item 3: the named amount of a range the caller only reads is not a permission to write it, beside a string literal
// Pre-registered from record 0086 item 3 (S19, the repair of `unname_gapped_lends`), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
void blk_adv(const char **o_s, char *s0, unsigned long n0)
    CERASTES_REQUIRES(cerastes_owns(*o_s) && cerastes_owns_range(s0, n0))
    CERASTES_ENSURES(cerastes_owns(*o_s) && cerastes_owns_range(s0, n0));
void adv(char *s, unsigned long n)
    CERASTES_REQUIRES(cerastes_reads_range(s, n))
    CERASTES_ENSURES(cerastes_reads_range(s, n))
{
  (void)"x"[0];
  const char *t = s;
  blk_adv(&t, s, n);
}
