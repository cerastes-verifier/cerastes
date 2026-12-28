// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 and item 9: a designation under `cerastes_old`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the `ensures`; UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && (cerastes_old(gp) == K) == (gp == K))  // <- here
{
  return gp == NULL;
}
