// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 6 (F2) twin, the carrier of a flag row of a member array dropped in a loop: the invariant quantifies over s.val of which val[2] is never written, a claim that holds whatever the element is
// Written by mutator-carriers as the carrier of a fault planted in the emitted Viper (record 0082 item 11); the rows were written before the file's first run
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool any_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

int unwritten_loop(void)
{
  struct table s;
  s.len = 4;
  s.val[0] = 1;
  s.val[1] = 1;
  s.val[3] = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(any_at, s.val, 4)) // <- unw
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return s.len;
}
