// expect: error precondition @ L39
// expect: error postcondition @ L49
// expect: error division-by-zero @ L53
// expect: error permission @ L60
// expect: error postcondition @ L77
// mode: c23, c++20
// twin: tests/memory/forall_global_contract_struct.c
// Pins: 0082 items 4, 5 and 7 (F3) twin over a global array of structures: `unfilled` calls with v[0].x == 0, `fill_zero` leaves a zero .x behind its ensures, `other_member` divides by v[0].y, of which the clause over .x says nothing (two members, two families), `no_atom` quantifies without owns(v) or reads(v); `falling` leaves an element below v[0].x behind the ensures that compares each with v[r].x
// Pre-registered from record 0082 item 7 (F3), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

struct P v[3];

int head(void)
    CERASTES_REQUIRES(cerastes_reads(v) && cerastes_forall(x_pos, v, 3))
    CERASTES_ENSURES(r, cerastes_reads(v) && r > 0)
{
  return v[1].x;
}

int unfilled(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(r, cerastes_owns(v))
{
  v[0].x = 0;
  v[1].x = 2;
  v[2].x = 3;
  return head(); // <- pre
}

void fill_zero(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(cerastes_owns(v) && cerastes_forall(x_pos, v, 3))
{
  v[0].x = 1;
  v[1].x = 0;
  v[2].x = 3;
} // <- post

int other_member(void)
    CERASTES_REQUIRES(cerastes_reads(v) && cerastes_forall(x_pos, v, 3))
    CERASTES_REQUIRES(100 / v[0].y >= 0) // <- leaf
    CERASTES_ENSURES(r, cerastes_reads(v) && r == 1)
{
  return 1;
}

void no_atom(void)
    CERASTES_REQUIRES(cerastes_forall(x_pos, v, 3)) // <- noatom
{
}


CERASTES_PURE bool x_ge_at(int i, const struct P *p, int n, int r)
{
  return !(0 <= i && i < n) || p[i].x >= p[r].x;
}

void falling(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(cerastes_owns(v) && cerastes_forall(x_ge_at, v, 3, 0))
{
  v[0].x = 2;
  v[1].x = 3;
  v[2].x = 1;
} // <- fall
