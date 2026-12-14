// expect: rejected spec_only_bad_form @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma template (item 16: no template; the fork's rule (v) refuses spec-only code inside a template, a template itself is `G` of no allowed form)
// Pre-registered from record 0074 (Part L), before any run: one rejection `spec_only_bad_form` at the marked line (a lemma template (item 16: no template; the fork's rule (v) refuses spec-only code inside a template, a template itself is `G` of no allowed form)). UNSURE: the EDG tag (`spec_only_bad_form`, or `spec_only_in_template`); a template is not `G`'s "one function definition". the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(template <typename T> void tl(T x) { })  // <- here

int keep(int x)
{
  return x;
}
