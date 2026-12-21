// expect: rejected spec_only_bad_form @ L8
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): (the advisor's escape, probed on frozen/base, session 9: it is refused already, before the new rule; this pins the combined outcome, which the new rule must not change) a bodiless lemma with an `ensures` that compares pointers: EDG itself refuses a spec-only declaration that is not a function definition (`spec_only_bad_form`, #3617), so a lemma without a body cannot be written and the call cannot hand the caller an equality (the pin lemma_reject_prototype_then_definition.c has the prototype form)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected spec_only_bad_form at the marked line (the existing outcome: read off frozen/base, which the new rule must not change), both modes, and nothing else printed
#include <cerastes.h>

CERASTES_LEMMA(void same_lemma(char *a, char *b)  // <- here
    CERASTES_ENSURES(a == b);)

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  CERASTES_GHOST(same_lemma(&x[1], &y[0]));
  return 1;
}
