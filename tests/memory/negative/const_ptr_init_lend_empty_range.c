// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_lend.c
// Pins: record 0078 item 11, "A lend through `gp`": a LISTED FALSE ALARM (fail closed): an empty range lent through `gp` to a callee that holds the block `gp` points into is `permission`, since the amount lent is zero
// Found by the first run of the built code (the draft had it in the positive)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static int of_k_range(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == K[0])
{
  (void)p;
  (void)n;
  return K[0];
}

int main(void)
{
  return of_k_range(gp, 0) - 1;  // <- here
}
