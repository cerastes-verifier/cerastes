// expect: error null-dereference @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_local_reassign.c
// Pins: record 0076 item 2, 6: a call after the local was set to null
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int walk(int x)
{
  int (*p)(int) = inc;
  int a = p(x);
  p = NULL;
  return p(a);  // <- here
}
