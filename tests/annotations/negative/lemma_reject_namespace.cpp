// expect: rejected cerastes-ghost @ L11
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma in a namespace (item 16: file scope, in no namespace; the fork's rule B5 closes hiding by lookup only for an overload set of spec-only routines)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma in a namespace (item 16: file scope, in no namespace; the fork's rule B5 closes hiding by lookup only for an overload set of spec-only routines)). UNSURE: the line of the refusal is the lemma's. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

namespace ns {
CERASTES_LEMMA(void ln(int x) { })  // <- here
}

int keep(int x)
{
  return x;
}
