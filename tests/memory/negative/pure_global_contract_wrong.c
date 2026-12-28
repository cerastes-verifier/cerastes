// expect: error precondition @ L32
// expect: error postcondition @ L39
// expect: error permission @ L43
// expect: error permission @ L48
// mode: c23, c++20
// twin: tests/memory/pure_global_contract.c
// Pins: 0082 items 7 and 10 (F3) twin: `negative_head` calls with first(g, 4) == -1, `wrong_element` returns g[1] where the ensures names first(g, 4), `no_atom` applies first to g without owns(g) or reads(g), `past` passes a count one more than g has
// Pre-registered from record 0082 items 7 and 10 (F3), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

int g[4];

int head(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(g, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(g) && r >= 0)
{
  return g[0];
}

int negative_head(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g[0] = -1;
  return head(); // <- pre
}

int wrong_element(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == first(g, 4))
{
  return g[1]; // <- post
}

void no_atom(void)
    CERASTES_REQUIRES(first(g, 4) >= 0) // <- noatom
{
}

void past(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(g, 5) >= 0) // <- past
{
}
