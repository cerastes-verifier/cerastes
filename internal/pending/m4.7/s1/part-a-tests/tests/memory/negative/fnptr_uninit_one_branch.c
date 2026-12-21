// expect: error uninitialized @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_uninit_assigned.c
// Pins: record 0076 item 6: the callee expression is a read of the local (record 0019): assigned on one branch only
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: exactly one error: the `fp != NULL` row on the unassigned value could add `null-dereference` at the same line (pointer_uninit_read.c reports only `uninitialized`)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int pick(int c, int x)
{
  int (*p)(int);
  if (c != 0) {
    p = inc;
  }
  return p(x);  // <- here
}
