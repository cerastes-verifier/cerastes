// expect: error overflow @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_result_guarded.c
// Pins: record 0076 item 6: the result may be INT_MAX: the addition is not guarded
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int next(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x) + 1;  // <- here
}
