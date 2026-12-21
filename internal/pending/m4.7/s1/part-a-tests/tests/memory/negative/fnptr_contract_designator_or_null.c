// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_contract_designator.c
// Pins: record 0076 item 4, 6: a `requires` that also admits null does not give the call its `fp != NULL`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int either(int (*f)(int), int x)
    CERASTES_REQUIRES(f == inc || f == NULL)
{
  return f(x);  // <- here
}
