// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L38
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_add.c
// Pins: 0065 items 1 and 7, question 515 (audit round C-a, finding 4: the audit saw `&p[e]` as a VALUE accepted in an element's index and in a quantifier's trailing argument of a contract, where `p + 1` is refused, and refused in a `pure` function's own contract and in a function's `decreases` by the encoder only): `&p[e]` as a value in a position that reads no memory is refused at its C line, in every one of the four: the index of an element read in a requires (`p[(int)(&p[1] != p)]`), a quantifier's trailing argument (`forall(nonneg, p, (int)(&p[1] != p))`), the `requires` of a `pure` function (item 1, home M8) and a function's `decreases` (item 7: Part D). One rejected form per function; the value is a bool converted to int so that the position is the only difference from the accepted form `&p[1] != p` of ptr_spec_result_add.c
// Pre-registered from audit round C-a (finding 4) and record 0065 item 7's paragraph on question 515, before any run on the joined build. UNSURE: the tag of every row (unsupported_expression is the tag of the encoder's `&p[e]` refusal; a `pure` function's own contract and a `decreases` may print unsupported_annotation or unsupported_type instead), and whether the `(int)(...)` conversion is read before the position's refusal (then the row's text is a conversion's: the tag stays)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int index_value(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && 0 <= p[(int)(&p[1] != p)])  // <- here
{
  (void)p;
  return n;
}

int quantifier_value(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_forall(nonneg, p, (int)(&p[1] != p)))  // <- here
{
  (void)p;
  return n;
}

CERASTES_PURE bool pure_own_contract(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && &p[1] != p)  // <- here
{
  return p[0] >= 0;
}

int measure_value(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1)
    CERASTES_DECREASES((int)(&p[1] != p))  // <- here
{
  (void)p;
  return n;
}
