// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: `gp == K2` for another block than `gp`'s own is no designation
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the `requires`; UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int K2[3] = {7, 8, 9};
static const int *gp = K;

static int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K2)  // <- here
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  return gp[0] + K2[0];
}

int main(void)
{
  return f();
}
