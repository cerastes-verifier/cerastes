// expect: rejected cerastes-spec_call_in_code @ L17
// expect: rejected cerastes-spec_call_in_code @ L17
// mode: c23, c++20
// twin: tests/annotations/seq_at.c
// Pins: 0074 items 2 and 3 (audit A note 8, N8): `cerastes_old(cerastes_seq_at(mk(), 0))` over an application of a `pure` function is refused by the front end as a specification function in code
// Pre-registered from audit A (N8, p/r4_ops2.c o16), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; corrected after its first run (question 160, test-mutator report 12): the run printed two `spec_call_in_code` at the clause in both modes (`mk` and the header's routine), not one
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) mk(void)
    CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{
  return cerastes_seq_of(int, 5, 6, 7);
}

void o16(int k)
    CERASTES_REQUIRES(cerastes_old(cerastes_seq_at(mk(), 0)) == 5)  // <- here
{
  (void)k;
}
