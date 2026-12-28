// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: an ordering of `gp` and K in an invariant is no designation (M8)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the invariant; UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && K <= gp)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return gp == NULL;
}

int main(void)
{
  return f();
}
