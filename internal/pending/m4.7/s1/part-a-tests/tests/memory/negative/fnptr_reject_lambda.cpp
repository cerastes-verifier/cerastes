// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a lambda converted to a function pointer (M7)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use()
{
  int (*p)(int) = [](int x) { return x; };  // <- here
  return p != nullptr;
}
