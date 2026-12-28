// expect: error invariant-preserved @ L27
// expect: error invariant-preserved @ L41
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): `gp == K` in a loop invariant, broken by a callee that may move `gp`, and by the loop's own write
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
// Corrected after the first run of the built code: `gp` is read so that the front end does not warn
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static const int *gp = K;

static void move(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
  gp = M;
}

int by_callee(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && gp == K)
    CERASTES_ENSURES(cerastes_owns(gp))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && gp == K)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    move();
    i++;
  }
  return gp == NULL;
}

int by_write(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && gp == K)
    CERASTES_ENSURES(cerastes_owns(gp))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && gp == K)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    gp = M;
    i++;
  }
  return gp == NULL;
}
