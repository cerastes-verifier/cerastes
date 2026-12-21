// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: `*f` as a value
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag; EDG may fold `*f` under the decay, in which case no reader sees a `*`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  int (*p)(int) = *f;  // <- here
  return p != NULL;
}
