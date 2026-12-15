// expect: error precondition @ L20
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma.cpp
// Pins: 0074 items 12 and 16: the argument `g.first(0)` is empty, the lemma's `requires 1 <= t.size()` fails at the ghost statement, one error
// Pre-registered from record 0074 (Part X), before any run: one error, `precondition` at the marked line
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
  CERASTES_GHOST(non_empty_first(g.first(0)));  // <- here
}
