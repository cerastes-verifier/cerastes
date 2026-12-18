// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a literal stored through a pointer to a pointer local (a pointer in memory): the literal read back from memory is not readable there; refused (M8). UNCERTAIN: tag, or an accepted store whose read-back is permission
// Pre-registered from record 0075 item 10 (M8) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
int store(void)
{
  const char *p = NULL;
  const char **pp = &p;
  *pp = "abc";  // <- here
  return 0;
}
