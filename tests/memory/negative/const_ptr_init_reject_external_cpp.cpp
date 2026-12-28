// expect: rejected cerastes-unsupported_expression @ L14
// mode: c++20
// twin: tests/memory/const_ptr_init_global_external.c
// Pins: record 0078 item 11 (b) with record 0041 item 3: C++'s external-linkage pointer global has an unknown value and no target: `gp == K` is no designation
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the check (the array comparison's refusal); UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
const int *gp = K;

int main()
{
  CERASTES_CHECK(gp == K);  // <- here
  return 0;
}
