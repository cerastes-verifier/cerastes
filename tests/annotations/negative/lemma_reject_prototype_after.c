// expect: rejected spec_only_redeclared_in_code @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an ordinary prototype after the lemma of the same name (EDG: a spec-only entity cannot be declared again in code)
// Pre-registered from record 0074 (Part L), before any run: one rejection `spec_only_redeclared_in_code` at the marked line (an ordinary prototype after the lemma of the same name (EDG: a spec-only entity cannot be declared again in code)). UNSURE: the EDG tag (`spec_only_redeclared_in_code`) and the line (the prototype's). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void post(int x) { })

void post(int x);  // <- here
