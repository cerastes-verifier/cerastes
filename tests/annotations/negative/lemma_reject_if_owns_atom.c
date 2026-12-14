// expect: rejected cerastes-call_in_annotation @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an ownership atom as an `if` condition in a lemma (not a value: the annotation reader's default refuses an atom outside a contract position)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-call_in_annotation` at the marked line (an ownership atom as an `if` condition in a lemma (not a value: the annotation reader's default refuses an atom outside a contract position)). UNSURE: none: the edg-backend-l3 probe printed `call_in_annotation` (the annotation reader's own refusal of `cerastes_owns` as an expression) at the `if`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int *p)
{
  if (cerastes_owns(*p)) {  // <- here
  }
})

int keep(int x)
{
  return x;
}
