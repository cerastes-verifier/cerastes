// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a literal converted to a pointer to unsigned char: a pointer conversion to another character type is not item 10's pointer local to the literal's own type; refused. UNCERTAIN: tag
// Pre-registered from record 0075 item 10 (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const unsigned char *p = (const unsigned char *)"abc";  // <- here
  return p[0];
}
