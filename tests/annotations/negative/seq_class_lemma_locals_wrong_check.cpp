// expect: error check @ L35
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma_locals.cpp
// Pins: 0074 items 12 and 16: the third lemma of the positive checks `w.size() == 2` for a local copied from the one-element `u`: the `check` fails at its line
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `check` at the marked line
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
  CERASTES_CHECK(w.size() == 2);  // <- here
})

void use_locals(void)
{
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>(1, 2));
  CERASTES_GHOST(copy_local(g));
  CERASTES_GHOST(branch_on_size(g));
  CERASTES_GHOST(chain_locals(g));
  CERASTES_CHECK(g.size() == 2);
}
