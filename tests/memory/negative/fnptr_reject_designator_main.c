// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23
// c-only: C++ forbids it in the front end or has its own rules
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a designator of `main` (program_start is reached once)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int main(void)
{
  int (*p)(void) = main;  // <- here
  return p == NULL;
}
