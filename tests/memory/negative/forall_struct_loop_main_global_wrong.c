// expect: error invariant-preserved @ L32
// expect: error invariant-preserved @ L42
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_main_global.c
// Pins: 0082 item 4 (F1b): the array place of `main`'s global array of structures, one error each: the first loop writes 3 into ga[1].x, against its invariant over the elements written so far; the second calls a function that owns the array and writes it, so the invariant over both elements does not survive the call
// Pre-registered from record 0082 item 4 and question 1981, after the Audit B probes auditor-b/p/g2_main_global_wrong.c and z6_main_global_call.c; corrected after its first run (question 160): the two header lines were one off the two marked lines
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

struct P ga[2];

void spoil(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(cerastes_owns(ga))
{
  ga[0].x = 3;
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_is_zero, ga, i))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    ga[i].x = 0;
    if (i == 1) {
      ga[i].x = 3;
    }
    i = i + 1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 2 && cerastes_forall(x_is_zero, ga, 2))  // <- here
  CERASTES_DECREASES(2 - j)
  while (j < 2) {
    spoil();
    j = j + 1;
  }
  return 0;
}
