// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_live_param.c
// Pins: a callee keeps the liveness share alone: the holder cannot give the block back at its `return` (the liveness row's own twin)
// Added after the group-row mutants of Part G1 (record 0078 item 4)
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

// Another unit defines it: it keeps the liveness share it is given.
void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

int holder(void)
{
  watch(&K);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
