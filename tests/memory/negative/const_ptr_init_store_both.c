// expect: error permission @ L19
// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b), one group per block: a function that names K and `gp`, and one with two pointer globals of one K, store through `(int *)gp`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at both stores (a group stated twice would be `write`)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;
static const int *gq = K;

int names_k_and_gp(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  int a = K[0];
  *(int *)gp = 1;  // <- here
  return a;
}

int two_of_one(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(gq) && gp == K && gq == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(gq))
{
  *(int *)gp = 1;  // <- here
  return gq[0];
}
