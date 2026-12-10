// expect: rejected cerastes-spec_call_in_code @ L10
// mode: c23
// twin: tests/annotations/seq_at.c
// Pins: 0074 item 2 (audit A note 8, N8): `&cerastes_seq_at(...)` is refused, never an lvalue to the reader (`cerastes_seq_at` is `T`, not an lvalue); today the tags are the pointer conversion and the `const void *` type, both at the clause
// Pre-registered from audit A (N8, p/b3_lvalue_addr.c), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; corrected after its first run (question 160, test-mutator report 12): the C23 run and the C++20 run give different tags (C folds `&*x` to `x`, so only the routine call in code is left to report): the pin is split by mode, this file is C23 only and the C++20 form is seq_reject_address_of_at_cpp.c
#include <cerastes.h>
#include <stddef.h>

int u1(int k)
    CERASTES_REQUIRES(&cerastes_seq_at(cerastes_seq_of(int, 1, 2), 0) != 0)  // <- here
{
  (void)k;
  return 1;
}
