// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_check.c
// Pins: 0082 item 8 (A1) twin, a carrier for a limit of the lint: a loop invariant whose clause reads st.top twice, once behind a guard (`c ? st.top : 0`) and once outright, with `!c` and st.top never written: the unguarded argument's flag row is the one guard, and it must stand beside the guarded read's
// Pre-registered from record 0082 item 8 (A1) before the first run: uninitialized at the invariant
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool between(int i, const int *a, int lo, int hi)
{
  return !(lo <= i && i < hi && i < 4) || a[i] >= 0;
}

int guarded(const int *a, bool c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && !c && a[0] == 1 && a[1] == 1 && a[2] == 1 && a[3] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
  (void)c;
  struct stack st;
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(between, a, c ? st.top : 0, st.top)) // <- guarded
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  st.top = 0;
  return st.top;
}
