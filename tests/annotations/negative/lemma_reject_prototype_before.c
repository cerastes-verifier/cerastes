// expect: rejected spec_only_redeclares @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an ordinary prototype before the lemma of the same name (EDG: the ghost declaration redeclares an entity that exists, the fork's B1)
// Pre-registered from record 0074 (Part L), before any run: one rejection `spec_only_redeclares` at the marked line (an ordinary prototype before the lemma of the same name (EDG: the ghost declaration redeclares an entity that exists, the fork's B1)). UNSURE: the EDG tag (`spec_only_redeclares` or `spec_only_names_existing`) and that both modes agree. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

void pre(int x);

CERASTES_LEMMA(void pre(int x) { })  // <- here
