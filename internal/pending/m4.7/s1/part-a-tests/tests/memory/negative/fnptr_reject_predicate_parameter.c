// expect: rejected cerastes-predicate @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a predicate with a function pointer parameter
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag (predicate_refused's, by the reader at encode.cpp 11614 region) and that the instance adds no second diagnostic
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PREDICATE bool is_set(int (*f)(int))  // <- here
{
  return f != NULL;
}

int use(int (*g)(int))
    CERASTES_REQUIRES(is_set(g))
{
  return g != NULL;
}
