// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23
// c-only: C's spelling of `thread_local` over a `const` pointer
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a) and record 0017: the refusals for a named constant stand before the new path: a `thread_local` `const` pointer
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_declaration at the declaration; UNSURE: the line may be the use
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static thread_local const int *const p = K;  // <- here

int main(void)
{
  return p[1] - 2;
}
