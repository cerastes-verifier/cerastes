// expect: rejected cerastes-program_macro_in_system_file @ L11
// mode: c23, c++20
// A macro of the program that the system header expands changes what the header says, and the verifier trusts the header's contracts as they are written, so the program is rejected at the macro's definition. Here `const` is erased before <stdio.h> is read.
// Derived from tests/annotations/negative/macro_channel_keyword_const.c.
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624), before any run on the fix; the test-mutator confirms the line on it (question 160).
// tag::source[]
#include <cerastes.h>

// A habit of an older compiler: a macro named like a keyword, defined
// before the system header that is full of that keyword.
#define const
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
// end::source[]
