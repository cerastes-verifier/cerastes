// expect: rejected cerastes-spec_call_in_code @ L13
// expect: rejected cerastes-spec_call_in_code @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 and 0069 item 11 (audit A SF1): a `__typeof__` in code whose expression is made of the header's sequence macros only (`cerastes_seq_len(cerastes_seq_empty(int))`) is a use of a specification function in code, like one over a user's `pure` function (seq_typeof_in_code.c)
// Pre-registered from audit A (SF1, p/t5_hdr_typeof_code.c), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; two lines: the front end reports each routine node of the header-only expression (the current build prints two errors at the line, both modes, [R] cerastes-fe), and the count is to be confirmed on frozen/a2
#include <cerastes.h>
#include <stddef.h>

size_t user(int k)
    CERASTES_REQUIRES(k >= 0)
{
  __typeof__(cerastes_seq_len(cerastes_seq_empty(int))) n = (size_t)k;  // <- here
  return n;
}
