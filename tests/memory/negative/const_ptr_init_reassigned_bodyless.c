// expect: error check @ L22
// expect: error lifetime @ L22
// expect: error pointer-comparison @ L22
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): a callee without a body that owns `gp` may move it
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check at the marked line
// Corrected after the first run of the built code: where `gp`'s target is unknown the comparison asks its two rows too
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

void move(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp));

int main(void)
{
  move();
  CERASTES_CHECK(gp == K);  // <- here
  return gp == NULL;
}
