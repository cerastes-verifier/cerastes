// expect: rejected cerastes-unsequenced_modification @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_local_reassign.c
// Pins: record 0076 item 6: the callee expression is sequenced as an argument is: an argument writes it
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag and line (records 0020 item 4 and 0021 item 4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(void)
{
  int (*p)(int) = inc;
  return p((p = dec, 1));  // <- here
}
