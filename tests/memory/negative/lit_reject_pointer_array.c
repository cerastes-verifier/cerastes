// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: an array of pointers initialized from literals: refused (M8). UNCERTAIN: tag and line
// Pre-registered from record 0075 item 10 (M8: an element of an array of pointers) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (the base binary's tag, calibrated)
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const char *names[2] = {"abc", "de"};  // <- here
  return names[0][0];
}
