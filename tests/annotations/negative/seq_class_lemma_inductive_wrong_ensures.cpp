// expect: error postcondition @ L20
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma_inductive.cpp
// Pins: 0074 items 12, 16 and 18: the inductive lemma of the positive with a false `ensures` (`t.first(1).size() == 2`): the body proves `== 1`, the postcondition fails at the lemma's closing line; the call in the ordinary function is not an error (the false fact is assumed there)
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `postcondition` at the lemma's closing `})` (the convention of lemma_else_postcondition.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void first_is_one(cerastes::seq<int> t)
    CERASTES_REQUIRES(1 <= t.size() && t.size() < 100)
    CERASTES_ENSURES(t.first(1).size() == 2)
    CERASTES_DECREASES(t.size())
{
  cerastes::seq<int> u = t.first(1);
  CERASTES_CHECK(u.size() == 1);
  if (t.size() != 1) {
    first_is_one(t.subseq(1));
  }
})  // <- here

void use_lemma(void)
{
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>(1, 2));
  CERASTES_GHOST(first_is_one(g));
  CERASTES_CHECK(g.first(1).size() == 1);
}
