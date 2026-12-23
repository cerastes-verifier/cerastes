// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a lambda converted to a function pointer (M7)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use()
{
  int (*p)(int) = [](int x) { return x; };  // <- here
  return p != nullptr;
}
