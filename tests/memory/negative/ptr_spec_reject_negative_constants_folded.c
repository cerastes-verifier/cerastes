// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_folded.c
// Pins: 0065 items 1 and 8 (the probe prints the tag cerastes-unsupported_expression, the checker's refusal of a constant-valued negative offset, at L11, L18 and L25, not the pre-registered cerastes-unsupported_annotation: re-registered, question 160; audit round C-b, finding W1: ACCEPTED on the audited build, and its function verifies whatever its body does, because the shape line states `0 <= 0 - 1`; a fix is being built): a constant negative offset written as a DIFFERENCE of constants, `p + (0 - 1)`, `&p[0 - 1]` and `owns(p[0 - 1])`, is rejected at its C line like the literal `p + -1`, `&p[-1]` and `owns(p[-1])` of ptr_spec_reject_negative_constants.c; the twin's `p + (2 - 1)` is a positive offset and verifies
// Pre-registered from record 0065 item 1 (question 512: a constant negative offset in an atom's base is refused at its C line) and the auditor's r18 and r50 of round C-b, before any run (the audited build accepts the first form, r18: exit 0 in both modes; r16, r17 and r19 show the three literal spellings refused; `&p[0 - 1]` and `owns(p[0 - 1])` were NOT run by the audit). UNSURE ON EVERY ROW: which spellings the fix reaches (the encoder's check tests a literal or a negated literal, the checker's a `Const`: a fix that folds a sum of constants may reach `0 - 1` and miss `&p[0 - 1]` or the element atom, each of them is a row of its own here so that the first run says which), and the tag (the same as the literal forms' is expected). Kept in a file of its own so that one spelling that is still accepted does not mask the others
#include <cerastes.h>

int neg_range_diff(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (0 - 1), n))  // <- here
{
  (void)p;
  return 0;
}

int neg_range_addr_diff(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(&p[0 - 1], n))  // <- here
{
  (void)p;
  return 0;
}

int neg_elem_diff(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns(p[0 - 1]))  // <- here
{
  (void)p;
  return 0;
}
