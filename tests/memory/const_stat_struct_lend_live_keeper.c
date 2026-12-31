// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 3 beside a `const` structure: a callee keeps the liveness share of the parameter that the holder lends it (`cerastes_live`); the holder, which promises nothing back, lends only from its own share of `p`'s object, never from its share of `A`
// Was the must-fail test const_stat_struct_lend_live_keep (before record 0086 the lend could take from `A`'s share and the holder was refused at its `return`)
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

// Another unit defines it: it keeps the liveness share it is given.
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
{
  int v = A.m0;
  watch(p);
  return v;
}

int main(void)
{
  return 0;
}
