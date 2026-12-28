// expect: rejected cerastes-unsupported_annotation @ L13
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: (b) and item 9: a designation `gp == K` in the contract of `main`
// Pre-registered from record 0078 item 11, before any run of this file: rejected cerastes-unsupported_annotation at the marked line
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

int main(void)
    CERASTES_ENSURES(r, r == 0 && gp == K)  // <- here
{
  return gp == NULL;
}
