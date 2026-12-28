// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20
// twin: tests/memory/const_ptr_init_constexpr.cpp
// Pins: record 0078 item 11: a `const` pointer that names a block in another pointer's initializer
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration; UNSURE: the text and tag (il-analyst-v P4: `computed address`)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static constexpr const int *p = K;
static const int *gq = p;  // <- here

int main(void)
{
  return gq == NULL;
}
