// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma overloaded by an ordinary function declared after it (the same rule, the other order)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma overloaded by an ordinary function declared after it (the same rule, the other order)). UNSURE: the line: the lemma's (the sweep names the spec-only routine) or the ordinary function's; the tag may be EDG's `spec_only_redeclared_in_code` only for a declaration that redeclares the lemma, which this does not. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void ov(int x) { })  // <- here

int ov(long x)
{
  return static_cast<int>(x);
}
