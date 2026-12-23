// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 11 (question 499, Flips X2): a structure passed and returned BY VALUE whose pointer leaf is in range: `{&p[0], 0}` and `{p, 1}` under `1 <= n`, the null leaf `{0, 2}`, and a named local `h = {p, 0}` passed and `h = {&p[0], 0}` returned: the leaf's explicit permission row (the structure pointer is well-formed, null allowed) holds at each call and return, as the callee's own check of `h.q` always held. The twins put `&p[n]` in the leaf: negative/range_struct_value_leaf_pass_past.c, negative/range_struct_value_leaf_return_past.c and negative/range_struct_value_leaf_nested_past.c
// Pre-registered from record 0065 item 11 (Flips X2) and the il-analyst's probes x2_pass_ok, x2_return_ok and x2_named_ok (build/m4.5e2/s4/il/x2/: exit 0 in both modes), before any run in this file: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *q;
  int k;
};

void takes(struct H h) CERASTES_ENSURES(true);

void pass_ok(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  takes((struct H){&p[0], 0});
  takes((struct H){p, 1});
  takes((struct H){0, 2});
}

void pass_named(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct H h = {p, 0};
  takes(h);
}

struct H give_ok(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return (struct H){&p[0], 0};
}

struct H give_named(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  struct H h = {&p[0], 0};
  return h;
}
