// expect: rejected cerastes-annotation_mismatch @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_block_extern.c
// Pins: record 0076 item 1: a block-scope `extern` declaration gives the variable another function type than the file-scope one: refused (a variable's secondary declarations carry their own `declared_type`: Part C's collector)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int (*hook)(int);

int use(int x)
    CERASTES_REQUIRES(cerastes_reads(hook))
    CERASTES_ENSURES(cerastes_reads(hook))
{
  extern first_fn *hook;  // <- here
  return hook != NULL ? hook(x) : x;
}
