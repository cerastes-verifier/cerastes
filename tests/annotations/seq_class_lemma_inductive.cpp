// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 12 and 16 (Audit X should-fix 1): an inductive lemma over the class: the body uses its class parameter in code position (the member calls `t.size()`, `t.first(1)`, the copy-initialized local `u`, the recursive call with the argument `t.subseq(1)` under `decreases t.size()`), as the C spelling's lemma does; called from an ordinary function through a ghost local
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: verifies (twin: negative/seq_class_lemma_inductive_wrong_ensures.cpp; the C spelling of this body verifies, audit-x/p/lemma_c_spelling.c). Fails on frozen/x4 (the lemma sweep refuses a parameter whose address a member call takes: "the address of the parameter t is taken"); expected to verify from x5
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void first_is_one(cerastes::seq<int> t)
    CERASTES_REQUIRES(1 <= t.size() && t.size() < 100)
    CERASTES_ENSURES(t.first(1).size() == 1)
    CERASTES_DECREASES(t.size())
{
  cerastes::seq<int> u = t.first(1);
  CERASTES_CHECK(u.size() == 1);
  if (t.size() != 1) {
    first_is_one(t.subseq(1));
  }
})

void use_lemma(void)
{
  CERASTES_GHOST(cerastes::seq<int> g = cerastes::seq<int>(1, 2));
  CERASTES_GHOST(first_is_one(g));
  CERASTES_CHECK(g.first(1).size() == 1);
}
