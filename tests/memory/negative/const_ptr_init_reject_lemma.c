// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: (b) and item 9: a designation `gp == K` in the contract of a lemma
// Pre-registered from record 0078 item 11, before any run of this file: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

CERASTES_LEMMA(void gp_lemma(void)
    CERASTES_REQUIRES(gp == K)  // <- here
    CERASTES_ENSURES(true)
{
})

int main(void)
{
  return gp == NULL;
}
