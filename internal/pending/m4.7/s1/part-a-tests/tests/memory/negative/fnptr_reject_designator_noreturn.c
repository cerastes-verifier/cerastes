// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a designator of a `noreturn` function
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

#include <stdlib.h>

[[noreturn]] void die(void)
{
  abort();
}

int use(void)
{
  void (*p)(void) = die;  // <- here
  return p != NULL;
}
