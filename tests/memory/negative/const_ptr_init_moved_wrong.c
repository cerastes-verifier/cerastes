// expect: error check @ L29
// expect: error lifetime @ L29
// expect: error pointer-comparison @ L29
// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global_moved.c
// Pins: record 0078 item 11 (b): a pointer global moved by a call that says so is not read as K, and one that was moved by an assignment in this function is not either
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check at both marked lines
// Corrected after the first run of the built code: after the call `gp`'s target is unknown, so the comparison asks its two rows too
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static const int *gp = K;

static void move(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp) && gp != K)
{
  gp = M;
}

int after_call(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && gp == K)
    CERASTES_ENSURES(cerastes_owns(gp))
{
  move();
  CERASTES_CHECK(gp == K);  // <- here
  return gp == NULL;
}

int after_assignment(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && gp == K)
    CERASTES_ENSURES(cerastes_owns(gp))
{
  gp = M;
  CERASTES_CHECK(gp == K);  // <- here
  return 0;
}
