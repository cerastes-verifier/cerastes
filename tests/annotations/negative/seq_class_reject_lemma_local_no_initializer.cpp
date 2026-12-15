// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma_locals.cpp
// Pins: 0074 item 16 (a lemma's local has an initializer; the class counterpart of the C spelling, `cerastes_seq(int) u;` in a lemma gives the same text on frozen/x5): a lemma local `cerastes::seq<int> u;` with no initializer is refused, not read as the empty sequence
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one rejection `cerastes-ghost` at the declaration (probe on frozen/x5: "the local u without an initializer (a lemma's local is declared with its value)")
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void no_initializer(cerastes::seq<int> t)
    CERASTES_REQUIRES(t.size() < 100)
{
  cerastes::seq<int> u;  // <- here
  CERASTES_CHECK(u.empty());
})

int keep(int x)
{
  return x;
}
