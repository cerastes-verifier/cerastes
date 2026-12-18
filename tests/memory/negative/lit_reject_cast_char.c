// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: an explicit cast of a literal to a pointer to const char: a written conversion around a literal is refused (M8), as the cast to unsigned char (lit_reject_cast_unsigned.c)
// Pre-registered from record 0075 item 10 (question 638: a cast) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const char *p = (const char *)"abc";  // <- here
  return p[0];
}
