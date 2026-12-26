// expect: rejected cerastes-unsupported_expression @ L19
// mode: c++20
// twin: tests/memory/const_stat_fn_deref_contract.c
// Pins: C++ refuses `*&hook` in a contract (record 0076 item 4: a function's address not written `f` or `&f`); C accepts it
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
    CERASTES_ENSURES(r, r == *&hook)  // <- here
{
  return hook;
}

int main(void)
{
  op f = pick();
  (void)f;
  return 0;
}
