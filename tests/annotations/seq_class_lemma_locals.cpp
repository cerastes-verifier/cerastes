// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 12 and 16 (Audit X should-fix 1): the other class shapes in a lemma body that the sweep of address-taken variables refused: a local copy-initialized from the parameter (`cerastes::seq<int> u = t;` and `u == t`), a branch on a member call (`if (t.size() == 0)`), a local copied from a local (`w = u`)
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: verifies (twin: negative/seq_class_lemma_locals_wrong_check.cpp; audit-x/p/lemma_b.cpp, lemma_d.cpp and lemma_g.cpp). Fails on frozen/x4 (the address-taken sweep); expected to verify from x5
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void copy_local(cerastes::seq<int> t)
    CERASTES_REQUIRES(t.size() < 100)
    CERASTES_ENSURES(t.size() < 100)
{
  cerastes::seq<int> u = t;
  CERASTES_CHECK(u == t);
})

CERASTES_LEMMA(void branch_on_size(cerastes::seq<int> t)
    CERASTES_REQUIRES(t.size() < 100)
    CERASTES_ENSURES(t.size() < 100)
{
  if (t.size() == 0) {
    CERASTES_CHECK(t.empty());
  } else {
    CERASTES_CHECK(1 <= t.size());
  }
})

CERASTES_LEMMA(void chain_locals(cerastes::seq<int> t)
    CERASTES_REQUIRES(t.size() < 100)
    CERASTES_ENSURES(t.size() < 100)
{
  cerastes::seq<int> u = cerastes::seq<int>(1);
  cerastes::seq<int> w = u;
  CERASTES_CHECK(w.size() == 1);
})

void use_locals(void)
{
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>(1, 2));
  CERASTES_GHOST(copy_local(g));
  CERASTES_GHOST(branch_on_size(g));
  CERASTES_GHOST(chain_locals(g));
  CERASTES_CHECK(g.size() == 2);
}
