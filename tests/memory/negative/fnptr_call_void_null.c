// expect: error null-dereference @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_call_void.c
// Pins: record 0076 item 6: a call of a local that holds the null constant
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void use(void)
{
  void (*p)(void) = NULL;
  p();  // <- here
}
