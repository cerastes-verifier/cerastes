// expect: error postcondition @ L21
// c-only: its positive is C only
// twin: tests/memory/const_stat_fn_deref_contract.c
// Pins: the block's value read through `*&hook`: a function that returns a null pointer does not return it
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
  return NULL;  // <- here
}

int main(void)
{
  op f = pick();
  (void)f;
  return 0;
}
