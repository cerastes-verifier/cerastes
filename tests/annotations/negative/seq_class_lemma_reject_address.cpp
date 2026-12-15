// expect: rejected cerastes-sequence @ L11
// expect: rejected cerastes-sequence @ L14
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma_locals.cpp
// Pins: 0074 item 16 (Audit X should-fix 1; the class counterpart of negative/lemma_reject_check_address_param.c): a real address of a class parameter in a lemma stays refused, whatever the member calls' implicit objects do for the sweep of address-taken variables: `&t` in a `check` is not a ghost expression
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: two rejections as frozen/x4 prints them: `cerastes-sequence` "an operator applied to a sequence" at the `&t` and `cerastes-sequence` "a ghost sequence ... where only a `pure` function's parameter or result stands one" at the lemma's first line (the parameter whose address is taken). UNSURE: the C spelling's twin (lemma_reject_check_address_param.c) is `unsupported_expression` at the `&x`, and from x5 (the sweep no longer refusing member calls) the first-line refusal may be the sweep's `cerastes-ghost` "the address of the parameter t is taken"; an expectation changed on the first run needs the reason in this header (question 160), a refusal of `&t` that is missing is a finding
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void address_of_parameter(cerastes::seq<int> t)  // <- here
    CERASTES_REQUIRES(t.size() < 100)
{
  CERASTES_CHECK(&t != NULL);  // <- here
})

int keep(int x)
{
  return x;
}
