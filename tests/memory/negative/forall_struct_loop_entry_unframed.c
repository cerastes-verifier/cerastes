// expect: error permission @ L31
// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_search.c
// Pins: 0082 item 4 (F1b): two rows that the lane's mutation check found no test to notice, one error each: `entry_past` reads p[0..3 - i) while p holds 2 elements, so only the framing row BEFORE the loop fails (after one iteration the count is 2), and `p[k].x == p[k].x` holds of any value, so without that row the program verifies; `kept_y` gave v[1].y alone to a callee that keeps it, so the `check` fails at the rows of the second leaf, x being still held (twin of the form: tests/memory/forall_struct_check_writes.c)
// Registered from record 0082 item 4 and the mutation lane's Silicon runs of the two programs' Viper (session 3), before the harness run of this file
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == p[k].x;
}

CERASTES_PURE bool x_le_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= p[k].y;
}

void entry_past(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_is_x, p, 3 - i))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}

void take_int(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));

int kept_y(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[2] = {{0, 1}, {1, 2}};
  take_int(&v[1].y);
  CERASTES_CHECK(cerastes_forall(x_le_y, v, 2));  // <- here
  return v[0].x;
}
