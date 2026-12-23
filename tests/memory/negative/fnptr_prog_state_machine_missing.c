// expect: error null-dereference @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_prog_state_machine.c
// Pins: R7: the table has no handler for the last state
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int state_fn(int event)
    CERASTES_ENSURES(r, 0 <= r && r < 3);

static int on_idle(int event)
    CERASTES_ENSURES(r, 0 <= r && r < 3)
{
  return event > 0 ? 1 : 0;
}

static int on_run(int event)
    CERASTES_ENSURES(r, 0 <= r && r < 3)
{
  return event < 0 ? 2 : 1;
}

static state_fn *const transitions[3] = {on_idle, on_run};

static int run(const int *events, int n)
    CERASTES_REQUIRES(cerastes_reads_range(events, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(events, n) && 0 <= r && r < 3)
{
  int state = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= state && state < 3)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    state = transitions[state](events[i]);  // <- here
    i++;
  }
  return state;
}

int main(void)
{
  int events[3] = {1, 0, -1};
  return run(events, 3) < 3 ? 0 : 1;
}
