// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_tentative.c
// Pins: record 0041 item 3: the same with external linkage: another unit may have written them, so nothing is known at the start of `main`
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x);

struct ops {
  step_fn *cb;
};

step_fn *hook;
struct ops gs;

int main(void)
{
  CERASTES_CHECK(hook == NULL && gs.cb == NULL);  // <- here
  return (hook != NULL) + (gs.cb != NULL);
}
