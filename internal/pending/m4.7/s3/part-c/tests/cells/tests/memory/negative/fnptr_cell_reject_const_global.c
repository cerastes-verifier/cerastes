// expect: rejected cerastes-unsupported_type @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 Not built (S15): a `const` global function pointer (UNSURE: the tag: today's text for a `const` pointer global is 'a pointer global variable', `unsupported_type`)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*const hook)(int) = inc;  // <- here

int main(void)
{
  return hook(1) > 0;
}
