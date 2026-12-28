// expect: error permission @ L17
// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 items 1 and 11: a store through `(int *)gp` into the block, in `main` and in a function that says `gp == K`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at both stores
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static void write_it(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(cerastes_reads(gp))
{
  ((int *)gp)[1] = 5;  // <- here
}

int main(void)
{
  *(int *)gp = 5;  // <- here
  write_it();
  return 0;
}
