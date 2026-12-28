// expect: error check @ L25
// expect: error lifetime @ L25
// expect: error pointer-comparison @ L25
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): a loop that assigns `gp` leaves it unknown
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check at the marked line
// Corrected after the first run of the built code: where `gp`'s target is unknown the comparison asks its two rows too
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static const int *gp = K;

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    gp = M;
    i++;
  }
  CERASTES_CHECK(gp == K);  // <- here
  return gp == NULL;
}
