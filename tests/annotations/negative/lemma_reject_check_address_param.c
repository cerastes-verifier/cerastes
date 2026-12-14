// expect: rejected cerastes-unsupported_expression @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (c): the address of a lemma's parameter taken in a `check` of the body (the sibling of `lemma_reject_local_pointer_address_param.c`, which takes it in a local's initializer): an address would make the parameter a memory cell
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-unsupported_expression` at the marked line (the first draft expected `cerastes-ghost`; the probe on the current build printed the annotation reader's tag, question 160: an address in a `check` is refused by the expression reader, as for any ordinary function)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  CERASTES_CHECK(&x != NULL);  // <- here
})

int keep(int x)
{
  return x;
}
