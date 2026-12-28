// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_type @ L16
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: a cast to `void *` is not one that only adds or drops `const`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration; UNSURE: the tag (a `const void *` global may be refused by its type)
// Corrected after the first run of the built code: the type's own refusal, at the declaration and at the use
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const void *gp = (const void *)K;  // <- here

int main(void)
{
  return gp == NULL;
}
