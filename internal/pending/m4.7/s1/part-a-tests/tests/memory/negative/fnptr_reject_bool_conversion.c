// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_null_guards.c
// Pins: record 0076 item Not built: a pointer stored into a `bool` (a conversion to another type, not a condition)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: item 2 accepts `p` as a condition and refuses every conversion to another type: which one this is
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  bool b = f;  // <- here
  return b;
}
