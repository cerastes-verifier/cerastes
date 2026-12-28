// expect: rejected cerastes-unsupported_type @ L10
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a): an `extern` `const` pointer with no definition in this file
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_declaration at the use; UNSURE: the tag and the line
// Corrected after the first run of the built code: an `extern` `const` pointer keeps the old refusal of a pointer global, at its declaration
#include <cerastes.h>
#include <stddef.h>

extern const int *const p;  // <- here

int f(void)
{
  return p[0];
}
