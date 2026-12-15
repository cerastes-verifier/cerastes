// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 12 and 16: a lemma with a `cerastes::seq<int>` parameter, its `requires` and `ensures` over the class, and its call `CERASTES_GHOST(non_empty_first(g.first(1)))` whose argument is a member call on a ghost local of the class type; the call's `requires` row is proved from the ghost local's two elements
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_lemma_precondition.cpp). UNSURE: a class-typed lemma parameter (the reader refuses it today as a struct by value) and a copy constructor over a member-call argument
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void non_empty_first(cerastes::seq<int> t)
    CERASTES_REQUIRES(1 <= t.size())
    CERASTES_ENSURES(t.first(1).size() <= t.size())
{
})

void use_lemma([[maybe_unused]] int k)
{
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>(k) + cerastes::seq<int>(2));
  CERASTES_GHOST(non_empty_first(g.first(1)));
  CERASTES_CHECK(g.first(1).size() <= g.size());
}
