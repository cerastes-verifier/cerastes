// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 item 8 and the advisor's settled answers of session 3: a SYMBOLIC offset that may be negative is accepted by the callee (`at_k` states no `0 <= k`; its own read p[k] passes the bound row because the shape line's `0 <= k` is a hypothesis of the callee), and a caller that passes a negative k fails at the call's shape row (`permission`: the atom would be based below the object's first slot)
// Pre-registered from record 0065 item 8, before any run: one permission at the call. UNSURE: the category (the advisor's answer says `permission`; an out-of-bounds row of the call's bound is the alternative) and whether the caller's own closing rows add an error
#include <cerastes.h>

int at_k(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == p[k])
{
  (void)n;
  return p[k];
}

int use(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 4 <= m)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)m;
  return at_k(q, -1, 2);  // <- here
}
