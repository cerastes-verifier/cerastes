// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23
// c-only: `K` and `gp` of external linkage in a `pure` function's file
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 and item 9: a designation in the contract of a `pure` function
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the `requires`; UNSURE: the tag
// Corrected after the first run of the built code: the refusal of a `const` array's read in a `pure` function's contract
#include <cerastes.h>
#include <stddef.h>

const int K[3] = {1, 2, 3};
const int *gp = K;

CERASTES_PURE int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)  // <- here
{
  return 1;
}
