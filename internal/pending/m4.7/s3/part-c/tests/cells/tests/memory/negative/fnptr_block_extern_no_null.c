// expect: error null-dereference @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_block_extern.c
// Pins: record 0076 items 6 and 9: a call through the block-scope `extern` declaration has the `fp != NULL` row
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int) = inc;

int use(int x)
    CERASTES_REQUIRES(cerastes_reads(hook))
    CERASTES_ENSURES(cerastes_reads(hook))
{
  extern unop_fn *hook;
  return hook(x);  // <- here
}
