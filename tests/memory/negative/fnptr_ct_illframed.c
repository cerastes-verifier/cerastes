// expect: error permission @ L10
// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_framed.c
// Pins: record 0076 item 1: a type's contract is checked once, at its own lines: a `requires` that reads `*p` before its `reads(*p)`, and an `ensures` that reads `*p` with no atom
#include <cerastes.h>
#include <stddef.h>

typedef int early_fn(int *p)
    CERASTES_REQUIRES(*p == 0 && cerastes_reads(*p))  // <- here
    CERASTES_ENSURES(r, cerastes_reads(*p));
typedef int unframed_fn(int *p)
    CERASTES_ENSURES(r, r == *p);  // <- here

int call_early(early_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  int x = 0;
  return f(&x);
}

int call_unframed(unframed_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  int x = 0;
  return f(&x);
}
