// expect: rejected cerastes-array_address_null_test @ L15
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a): `p != NULL` over a `const` pointer that stands for an array is refused as for the array
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the check; UNSURE: the tag
// Corrected after the first run of the built code: K's own tag for the null test
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *const p = K;

int main(void)
{
  CERASTES_CHECK(p != NULL);  // <- here
  return 0;
}
