// expect: rejected cerastes-spec_call_in_code @ L12
// expect: rejected cerastes-spec_call_in_code @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (audit A SF1): an array bound `sizeof(cerastes_seq_len(cerastes_seq_empty(int)))` in code is refused: the sequence macros stand only in annotations and `pure` functions
// Pre-registered from audit A (SF1, p/t5_hdr_array_bound.c), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; two lines: the front end reports each routine node of the header-only expression (the current build prints two errors at the line, both modes, [R] cerastes-fe), and the count is to be confirmed on frozen/a2
#include <cerastes.h>
#include <stddef.h>

int user(int k)
{
  int a[sizeof(cerastes_seq_len(cerastes_seq_empty(int)))];  // <- here
  a[0] = k;
  return a[0];
}
