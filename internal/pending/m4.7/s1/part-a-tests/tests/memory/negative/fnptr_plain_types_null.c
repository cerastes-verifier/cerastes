// expect: error precondition @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_plain_types.c
// Pins: record 0076 item 1, 6: a value of one spelling passed to another spelling carries no non-null fact
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);
typedef int unop_fn(int);

int by_function_type(unop_fn *f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int by_typedef(unop f, int x)
{
  return by_function_type(f, x);  // <- here
}
