// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a literal read through a pointer local, converted to a pointer to non-const and written: a conversion that drops a qualifier is refused (0040 item 2), so the write the program is after never reaches the block's permission. UNCERTAIN: tag
// Pre-registered from record 0075 items 8 and 10 (0040 item 2) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
void clobber(void)
{
  const char *p = "abc";
  char *q = (char *)p;  // <- here
  q[0] = 'x';
}
