// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_type @ L16
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: `&K` of an array is not the address of its first element
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration; UNSURE: the tag
// Corrected after the first run of the built code: the type's own refusal, at the declaration and at the use
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int (*gp)[3] = &K;  // <- here

int main(void)
{
  return gp == NULL;
}
