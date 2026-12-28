// expect: error postcondition @ L18
// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): a wrong value read through a pointer global, in `main` and in a function that says `gp == K`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check in `main`, postcondition at the return; (the header's expect lines are in the order of the markers)
// Corrected after the first run of the built code: the two expect lines were in the wrong order for the marked lines
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static int second(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp) && r == 3)
{
  return gp[1];  // <- here
}

int main(void)
{
  int a = gp[1];
  CERASTES_CHECK(a == 3);  // <- here
  return a + second();
}
