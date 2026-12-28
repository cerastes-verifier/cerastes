// expect: rejected cerastes-unsupported_attribute @ L12
// mode: c23
// c-only: the `weak` definition after its `extern` declaration
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a) and record 0017: a weak `const` pointer
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_attribute at the definition
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
extern const int *const p;
__attribute__((weak)) const int *const p = K;  // <- here

int main(void)
{
  return p[1] - 2;
}
