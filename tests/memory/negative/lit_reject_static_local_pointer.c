// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a static local pointer initialized from a literal: item 10 names a pointer local, and a static local's initializer is a constant of the unit (as the file-scope pointer of char_reject_global_string_pointer.c); refused. UNCERTAIN: tag and whether C1 reads it
// Pre-registered from record 0075 item 10 (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  static const char *p = "abc";  // <- here
  return p[0];
}
