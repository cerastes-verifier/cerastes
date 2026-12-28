// expect: error check @ L45
// expect: error out-of-bounds @ L53
// expect: error out-of-bounds @ L53
// expect: error permission @ L62
// expect: error uninitialized @ L73
// expect: error permission @ L85
// expect: error out-of-bounds @ L92
// expect: error out-of-bounds @ L92
// expect: error uninitialized @ L103
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_writes.c
// Pins: 0061 item 10, 0082 item 4 (F1b): a check over members, one error each: `wrong_fact` writes x > y into one element; `past` names one element more than the array has (one bound row per member read, so two); `kept` gave v[1] to a callee that keeps it; `unwritten` leaves v[1].y unwritten (the flag row, not the fact row, as negative/forall_check_local_unwritten.c); `past_range` names one element more than the range the function holds; `guard_past` and `guard_unwritten` take a guard that reads a member (`!range || !used || v >= 0`): an element past the array still draws the bound row of each member, and a used element without a value the flag row
// Pre-registered from record 0061 item 10 and record 0082 item 4 (F1b), before the code; corrected after its first run (question 160): `past` reports one bound row per member read (record 0082 item 4), so `out-of-bounds` stands twice
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_le_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= p[k].y;
}

struct I {
  bool used;
  int v;
};

CERASTES_PURE bool used_nonneg(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !p[k].used || p[k].v >= 0;
}

void take(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p));

int wrong_fact(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[2] = {{0, 1}, {1, 2}};
  v[1].x = 3;
  CERASTES_CHECK(cerastes_forall(x_le_y, v, 2));  // <- here
  return v[0].x;
}

int past(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[2] = {{0, 1}, {1, 2}};
  CERASTES_CHECK(cerastes_forall(x_le_y, v, 3));  // <- here
  return v[0].x;
}

int kept(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[2] = {{0, 1}, {1, 2}};
  take(&v[1]);
  CERASTES_CHECK(cerastes_forall(x_le_y, v, 2));  // <- here
  return v[0].x;
}

int unwritten(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[2];
  v[0].x = 0;
  v[0].y = 1;
  v[1].x = 1;
  CERASTES_CHECK(cerastes_forall(x_le_y, v, 2));  // <- here
  return v[0].x;
}

void past_range(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  p[0].x = 0;
  p[0].y = 0;
  p[1].x = 0;
  p[1].y = 0;
  CERASTES_CHECK(cerastes_forall(x_le_y, p, 3));  // <- here
}

int guard_past(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2] = {{true, 1}, {false, 0}};
  CERASTES_CHECK(cerastes_forall(used_nonneg, v, 3));  // <- here
  return v[1].v;
}

int guard_unwritten(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[1].used = false;
  v[1].v = 0;
  CERASTES_CHECK(cerastes_forall(used_nonneg, v, 2));  // <- here
  return v[1].v;
}
