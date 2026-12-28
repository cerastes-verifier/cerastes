// expect: error precondition @ L42
// expect: error postcondition @ L53
// expect: error postcondition @ L61
// expect: error permission @ L64
// expect: error permission @ L69
// expect: error postcondition @ L93
// expect: error postcondition @ L103
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 item 7 (F3) twin, one fault per function: `unfilled` calls with g[0] == 0 (the callee's quantified requires), `fill_zero` leaves a zero element behind its quantified ensures, `write_two` changes g[1] while its ensures claims that every element but g[0] keeps its old value, `no_atom` quantifies over g with no owns(g) or reads(g), `past` names one element more than g has; `fill_nonnull_zero` and `fill_null_or_zero` leave a zero element behind a quantifier whose function takes the pointer's own value, the second true of a null pointer: the global's address is not null
// Pre-registered from record 0082 item 7 (F3), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool kept(int i, const int *a, int n, int j)
{
  return !(0 <= i && i < n && i != j) || a[i] == cerastes_old(a[i]);
}

int g[4];

int second(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  return g[1];
}

int unfilled(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g[0] = 0;
  g[1] = 2;
  g[2] = 3;
  g[3] = 4;
  return second(); // <- pre
}

void fill_zero(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
{
  g[0] = 1;
  g[1] = 0;
  g[2] = 3;
  g[3] = 4;
} // <- post

void write_two(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(kept, g, 4, 0))
{
  g[0] = 1;
  g[1] = 2;
} // <- old

void no_atom(void)
    CERASTES_REQUIRES(cerastes_forall(pos_at, g, 4)) // <- noatom
{
}

void past(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 5)) // <- past
    CERASTES_ENSURES(cerastes_reads(g))
{
}


CERASTES_PURE bool nonnull_pos(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || (a != nullptr && a[i] > 0);
}

CERASTES_PURE bool null_or_pos(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a == nullptr || a[i] > 0;
}

void fill_nonnull_zero(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(nonnull_pos, g, 4))
{
  g[0] = 1;
  g[1] = 0;
  g[2] = 3;
  g[3] = 4;
} // <- notnull

void fill_null_or_zero(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(null_or_pos, g, 4))
{
  g[0] = 1;
  g[1] = 0;
  g[2] = 3;
  g[3] = 4;
} // <- isnull
