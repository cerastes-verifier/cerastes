// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item 2, 3: nothing is known about two pointer parameters
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int same(int (*f)(int), int (*g)(int))
    CERASTES_ENSURES(r, r == 1)
{
  return f == g;  // <- here
}
