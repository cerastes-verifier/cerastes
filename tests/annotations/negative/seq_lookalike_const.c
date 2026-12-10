// expect: rejected cerastes-pure_function @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 1 (audit A SF2): `int (*)(const struct cerastes_seq_tag_ *)` is a lookalike of `cerastes_seq(int)`, not the header's type: any other function-pointer type stays refused, as a function pointer (`unsupported_type`, as tests/scalar/negative/reject_function_pointer.c) at the parameter that has it
// Pre-registered from audit A (SF2, p/e1_lookalike_const.c), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; corrected after its first run (question 160, test-mutator report 12): the generic refusal of any function-pointer parameter is `pure_function` ("a parameter has a type a contract cannot hold", edg-backend report 8), not `unsupported_type` (my guess); the error is the one expected, at the same function
#include <cerastes.h>
#include <stddef.h>

typedef int (*cq)(const struct cerastes_seq_tag_ *);

CERASTES_PURE size_t f1(cq s)  // <- here
    CERASTES_REQUIRES(cerastes_seq_len(s) < 5)
{
  return cerastes_seq_len(s);
}
