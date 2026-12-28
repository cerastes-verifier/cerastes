// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 and item 9: a designation in the contract of a function without a body
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the `requires`; UNSURE: the tag
// Corrected after the first run of the built code: the refusal of a trusted contract over a `const` array; the `ensures` atom that cascaded from it is gone
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K);  // <- here

int main(void)
{
  return f() + (gp == NULL);
}
