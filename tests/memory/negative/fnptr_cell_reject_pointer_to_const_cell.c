// expect: rejected cerastes-unsupported_type @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 Not built (S15; C6): a `const` function-pointer local whose address is taken is refused (`p`), so no `K *const *` can point to it; `param`'s pointee of the same type is read since question 749
// Pre-registered from record 0076 before Part C's code; `param` was a rejection of this file until question 749 (M4.7 session 5) opened `K *const *` as a parameter
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

// accepted since question 749
int param(int (*const *pp)(int))
{
  return pp != NULL;
}

int local(void)
{
  int (*const p)(int) = inc; int (*const *pp)(int) = &p;  // <- here
  return pp != NULL;
}
