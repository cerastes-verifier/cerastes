// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a UTF-16 string literal as a pointer local's initializer: refused (M8)
// Pre-registered from record 0075 item 10 (M8: wide and UTF literals) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
#include "../headers/char_wide_types.h"
int first(void)
{
  const wide16_t *p = u"abc";  // <- here
  return p[0];
}
