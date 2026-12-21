// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_params.c
// Pins: record 0076 item Not built: a conversion to `void *`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag (`unsupported_type` is possible); ISO C forbids the cast, which `-Wpedantic` reports and EDG may warn on
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int))
{
  return (void *)f == NULL;  // <- here
}
