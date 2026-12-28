// expect: error permission @ L28
// expect: error permission @ L35
// expect: error permission @ L46
// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/forall_struct_types.c
// Pins: 0082 item 4 (F1a) twin: only the range of the other structure type is owned, so the read p[i].x under the binder is not framed (a site of another type gives no disjunct); `nothing_owned`: the quantifier stands first and nothing at all is held; `other_member_held`: only the `y` of the element is held, through another formal, and the second read of `x` stands behind reads of both members, so its framing row reads every trigger leaf (carries the lint's limit of record 0082 item 11: that row framed as the read of `y` would verify it); the last two functions were registered before their first run, after the code, from the second audit of the lint; `atom_after`, registered before its first run: the range of `p` stands after the quantifier in the contract, so nothing holds the read where the clause stands (carries the lint's limit: a row framed by a later atom would verify it)
// Pre-registered from record 0082 item 4 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct R {
  int x;
  int y;
};

CERASTES_PURE bool px_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void pick(const struct P *p, struct R *s, int n)
    CERASTES_REQUIRES(cerastes_owns_range(s, n) && 0 < n && cerastes_forall(px_pos, p, n)) // <- here
{
  (void)n;
  s[0].x = -1;
}

void nothing_owned(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_forall(px_pos, p, n)) // <- here
{
}

CERASTES_PURE bool x_twice(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (i > 3 && p[i].x > 0 && p[i].y > 0) || p[i].x < 5;
}

void other_member_held(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(q->y) && q == p)
    CERASTES_REQUIRES(cerastes_forall(x_twice, p, 1)) // <- here
{
}

void atom_after(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_forall(px_pos, p, n) && cerastes_reads_range(p, n)) // <- here
{
}
