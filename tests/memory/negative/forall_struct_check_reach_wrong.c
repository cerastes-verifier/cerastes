// expect: error uninitialized @ L40
// expect: error uninitialized @ L51
// expect: error uninitialized @ L62
// expect: error out-of-bounds @ L70
// expect: error out-of-bounds @ L70
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_reach.c
// Pins: 0082 item 4 (F1b), 0061 item 10: a part of a guard that reads memory and is not a conjunct or a negated disjunct is left out whole, so the flag row keeps every element the read takes: `disjunction_guard` leaves v[1].v unwritten behind `p[k].used || k == 0` (a reach that kept `k == 0` would skip element 1), `negated_conjunction_guard` leaves v[0].v unwritten behind `!(p[k].used && k == 0)` (a reach that kept `k != 0` would skip element 0), `wrapped_conjunction` leaves a used element's `.v` unwritten, and `past` names one element more than the array has (one bound row per member read, so two). The claims on `.v` hold for every value, so the flag row is the only row that can stop these programs
// Pre-registered from record 0082 item 4 (the reach, session 3), before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct I {
  bool used;
  int v;
};

CERASTES_PURE bool used_or_first(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || ((p[k].used || k == 0) && (p[k].v >= 0 || p[k].v < 0));
}

CERASTES_PURE bool not_used_first(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || (!(p[k].used && k == 0) ? (p[k].v >= 0 || p[k].v < 0) : true);
}

CERASTES_PURE bool used_any(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m && p[k].used) || p[k].v >= 0 || p[k].v < 0;
}

int disjunction_guard(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = false;
  v[0].v = 1;
  v[1].used = true;
  CERASTES_CHECK(cerastes_forall(used_or_first, v, 2));  // <- here
  return v[0].used ? 1 : 0;
}

int negated_conjunction_guard(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = false;
  v[1].used = true;
  v[1].v = 2;
  CERASTES_CHECK(cerastes_forall(not_used_first, v, 2));  // <- here
  return v[0].used ? 1 : 0;
}

int wrapped_conjunction(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[1].used = false;
  v[1].v = -1;
  CERASTES_CHECK(cerastes_forall(used_any, v, 2));  // <- here
  return v[1].used ? 1 : 0;
}

int past(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2] = {{true, 1}, {false, -1}};
  CERASTES_CHECK(cerastes_forall(used_any, v, 3));  // <- here
  return v[1].used ? 1 : 0;
}
