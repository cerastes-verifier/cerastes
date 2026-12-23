// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_tentative.c
// Pins: record 0076 item 9: the member of a structure global read with no atom of it, past a short circuit on a function pointer global that is held: `permission` at the read
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int step_fn(int x);

struct ops {
  step_fn *cb;
};

step_fn *hook;
struct ops gs;

int use(void)
    CERASTES_REQUIRES(cerastes_reads(hook) && hook == NULL)
    CERASTES_ENSURES(cerastes_reads(hook))
{
  CERASTES_CHECK(hook == NULL && gs.cb == NULL);  // <- here
  return 0;
}
