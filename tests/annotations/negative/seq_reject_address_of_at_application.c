// expect: rejected cerastes-spec_call_in_code @ L16
// mode: c23
// twin: tests/annotations/seq_at.c
// Pins: 0074 item 2 (audit A note 8, N8): `&cerastes_seq_at(mk(), 0)` over an application of a `pure` function is refused: the front end reports the application as a specification function in code (the copy under `&` is no excused position)
// Pre-registered from audit A (N8, p/r4_ops2.c o15), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; corrected after its first run (question 160, test-mutator report 12): the C23 run and the C++20 run give different tags (C folds `&*x` to `x`, so only the routine call in code is left to report): the pin is split by mode, this file is C23 only and the C++20 form is seq_reject_address_of_at_application_cpp.c
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) mk(void)
    CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{
  return cerastes_seq_of(int, 5, 6, 7);
}

void o15(int k)
    CERASTES_REQUIRES(&cerastes_seq_at(mk(), 0) != 0)  // <- here
{
  (void)k;
}
