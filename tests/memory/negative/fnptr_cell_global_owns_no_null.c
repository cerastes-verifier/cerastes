// expect: error null-dereference @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_owns.c
// Pins: record 0076 item 9: a global's value is not stated non-null by its type: `reads(hook)` alone does not let it be called
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*hook)(int);

static int fire(int x)
    CERASTES_REQUIRES(cerastes_reads(hook))
    CERASTES_ENSURES(r, cerastes_reads(hook))
{
  return hook(x);  // <- here
}

int main(void)
{
  return fire(1);
}
