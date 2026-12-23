// expect: rejected cerastes-ghost @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a ghost local of a function pointer type
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int x)
{
  CERASTES_GHOST(int (*g)(int) = nullptr);  // <- here
  return x;
}
