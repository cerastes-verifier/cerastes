// expect: rejected cerastes-ghost @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a ghost local of a function pointer type
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: the form of the initializer; tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int x)
{
  CERASTES_GHOST(int (*g)(int) = nullptr);  // <- here
  return x;
}
