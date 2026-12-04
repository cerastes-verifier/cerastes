// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_offset_struct.c
// Pins: 0065 item 7's amendment (session 3, after audit round C-a; il-analyst report 8, question 1): a MEMBER read through pointer arithmetic in a contract, `(p + 1)->x`, stays rejected (M8, item 1's table; fail closed), while the element read `p[1]` and `*(p + 1)` over a scalar pointee is built and the member read is written `p[1].x` in a contract (record 0064; the twin's `first_x`)
// Pre-registered from the il-analyst's report 8 (the encoder's refusal of `(p + i)->x` at its C line, `unsupported_annotation`: "a place of a contract reached through pointer arithmetic ... M8") and the brief of Task 5 item 10, before any run on the joined build. UNSURE: the tag (unsupported_annotation by that probe's text; the checker's `contract_arith_element` may refuse it first with another tag) and the line
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int first(struct S *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && (p + 1)->x == 0)  // <- here
{
  (void)p;
  return n;
}
