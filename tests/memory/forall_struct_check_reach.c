// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1b), 0061 item 10: the reach of a `check`'s rows over members where the guard of the read of `.v` reads memory: a disjunction in front of `&&`, a negated conjunction as the condition of `?:`, and a conjunction wrapped in `!` that is taken apart (`!(range && used) || v >= 0`); with every `.v` written the rows hold and no element past the array is asked
// Pre-registered from record 0082 item 4 (the reach, session 3), before any run of this file: verifies
#include <cerastes.h>
#include <stddef.h>

struct I {
  bool used;
  int v;
};

CERASTES_PURE bool used_or_first(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || ((p[k].used || k == 0) && p[k].v >= 0);
}

CERASTES_PURE bool not_used_first(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || (!(p[k].used && k == 0) ? p[k].v >= 0 : true);
}

CERASTES_PURE bool used_nonneg(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m && p[k].used) || p[k].v >= 0;
}

int disjunction_guard(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = false;
  v[0].v = 1;
  v[1].used = true;
  v[1].v = 2;
  CERASTES_CHECK(cerastes_forall(used_or_first, v, 2));
  return v[0].used ? 1 : 0;
}

int negated_conjunction_guard(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = false;
  v[0].v = 1;
  v[1].used = true;
  v[1].v = 2;
  CERASTES_CHECK(cerastes_forall(not_used_first, v, 2));
  return v[0].used ? 1 : 0;
}

int wrapped_conjunction(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[0].v = 1;
  v[1].used = false;
  v[1].v = -1;
  CERASTES_CHECK(cerastes_forall(used_nonneg, v, 2));
  return v[1].used ? 1 : 0;
}
