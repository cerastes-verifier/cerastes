// expect: error precondition @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_incomplete_contract.c
// Pins: C9.9: the type's `requires` is asked at the call of the member
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct widget;

typedef int cb_fn(struct widget *self)
    CERASTES_REQUIRES(self != NULL)
    CERASTES_ENSURES(r, r >= 0);

struct widget {
  cb_fn *cb;
  int k;
};

int fire(struct widget *w)
    CERASTES_REQUIRES(cerastes_reads(*w) && w->cb != NULL)
    CERASTES_ENSURES(r, cerastes_reads(*w))
{
  return w->cb(NULL);  // <- here
}
