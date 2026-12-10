// expect: rejected cerastes-spec_call_in_code @ L10
// expect: rejected cerastes-spec_call_in_code @ L10
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 and 0069 item 11 (audit A SF1): a typedef of a `__typeof__` over the header's macros only (`cerastes_seq_at(cerastes_seq_of(long, 1), 0)`) is refused
// Pre-registered from audit A (SF1, p/t5_hdr_typedef_code.c), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; two lines: the front end reports each routine node of the header-only expression (the current build prints two errors at the line, both modes, [R] cerastes-fe), and the count is to be confirmed on frozen/a2
#include <cerastes.h>
#include <stddef.h>

typedef __typeof__(cerastes_seq_at(cerastes_seq_of(long, 1), 0)) elem_t;  // <- here

elem_t user(elem_t k)
{
  return k;
}
