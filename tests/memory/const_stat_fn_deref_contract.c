// expect: verified
// expect: native-ok
// c-only: C++ refuses the shape, `negative/const_stat_fn_reject_deref_contract.cpp`
// Pins: `*&hook` of a `const` function pointer in a contract of the file itself reads the block in C (record 0078 item 4)
// From Audit G1's probes (record 0078 item 4, Part G1)
#include <cerastes.h>
#include <stddef.h>

typedef int (*op)(int);

static int inc(int x)
{
  return x < 10 ? x + 1 : 0;
}

static op const hook = inc;

op pick(void)
    CERASTES_ENSURES(r, r == *&hook)
{
  return hook;
}

int main(void)
{
  op f = pick();
  (void)f;
  return 0;
}
