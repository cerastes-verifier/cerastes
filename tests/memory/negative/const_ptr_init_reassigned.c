// expect: error check @ L26
// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): `gp` reassigned, in `main` and by another function, is not read as K any more
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check at both marked lines
// Corrected after the first run of the built code: the two checks stand in two functions (a failed `check` is assumed after it, and `a == 2` beside `a == 8` hid the second)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static const int *gp = K;

static void move(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp) && gp == NULL)
{
  gp = NULL;
}

int main(void)
{
  gp = M;
  int a = gp[1];
  CERASTES_CHECK(a == 2);  // <- here
  return a;
}

int after_call(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
  move();
  CERASTES_CHECK(gp == K);  // <- here
  return 0;
}
