// expect: rejected cerastes-call_in_annotation @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item 6: a call through a pointer in a `check`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  CERASTES_CHECK(f(0) == 0 || f != NULL);  // <- here
}
