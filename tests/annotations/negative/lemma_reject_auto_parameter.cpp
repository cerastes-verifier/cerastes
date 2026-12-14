// expect: rejected spec_only_bad_form @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an `auto` parameter of a lemma (an abbreviated function template; EDG refuses it as a spec-only form that is not one function definition)
// Pre-registered from record 0074 (Part L), before any run: one rejection `spec_only_bad_form` at the marked line (an `auto` parameter of a lemma (an abbreviated function template; EDG refuses it as a spec-only form that is not one function definition)). UNSURE: none: the edg-backend-l3 probe printed EDG #3617 `spec_only_bad_form` at the lemma's line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void au(auto x) { })  // <- here

int keep(int x)
{
  return x;
}
