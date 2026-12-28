// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 11 (F2), the carrier of one member array read as another in every place of a clause, in a `check` (the lint cannot see it): s.a holds positive elements only and s.b holds a zero, so that a clause over s.b read over s.a would lose this row; the loop form is forall_member_two_arrays_loop_wrong.c
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a[2];
  int b[2];
};

CERASTES_PURE bool pos_at(int i, const int *x, int n)
{
  return !(0 <= i && i < n) || x[i] > 0;
}

int in_check(void)
{
  struct pair s = {{1, 2}, {1, 0}};
  CERASTES_CHECK(cerastes_forall(pos_at, s.b, 2)); // <- chk
  return s.a[0];
}
