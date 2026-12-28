// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: a member of a pointer structure global is not a pointer global: the block's address in it stays refused
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration
// Corrected after the first run of the built code: the read of a `const` structure global's member added a second refusal
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
struct R {
  const int *p;
};
static struct R r = {K};  // <- here

int main(void)
{
  return r.p == NULL;
}
