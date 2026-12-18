// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: __DATE__ as the initializer of a pointer local
// Pre-registered from record 0075 items 8 and 10 (Audit A's B1) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const char *p = __DATE__;  // <- here
  return p[0];
}
