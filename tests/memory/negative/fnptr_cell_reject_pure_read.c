// expect: rejected cerastes-pure_function @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 Not built (C6): a `pure` function that reads and compares a function pointer through `K **` (the pure reader takes a pointer to a pointer today; signature, clause and body on one line, so either place is that line; no use site; UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE bool is_set(int (**pp)(int)) CERASTES_REQUIRES(cerastes_reads(*pp)) { return *pp != NULL; }  // <- here

int use(int x)
{
  return x;
}
