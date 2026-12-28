// expect: error precondition @ L23
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): a function that says `gp == K` called after `gp` was moved
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: precondition at the call
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static const int *gp = K;

static int second(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 2)
{
  return gp[1];
}

int main(void)
{
  gp = M;
  return second();  // <- here
}
