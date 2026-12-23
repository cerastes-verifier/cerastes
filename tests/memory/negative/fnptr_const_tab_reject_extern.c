// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_external.c
// Pins: R7 advisor (e): `extern K *const t[3];` without an initializer, as for `const int`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

extern unop const table[3];  // <- here

int use(void)
{
  return table[0] != NULL;
}
