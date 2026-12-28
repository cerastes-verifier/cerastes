// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_live_param.c
// Pins: a callee keeps the liveness share alone; the next call of a holder needs the whole share (the liveness row before a call)
// Added after the group-row mutants of Part G1 (record 0078 item 4)
#include <cerastes.h>
#include <stddef.h>

static const int K = 4;

void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

int inner(void)
    CERASTES_ENSURES(r, r == 4)
{
  const int *q = &K;
  return *q;
}

int main(void)
{
  watch(&K);
  int b = inner();  // <- here
  (void)b;
  return 0;
}
