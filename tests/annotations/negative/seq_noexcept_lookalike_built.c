// expect: rejected cerastes-pure_function @ L11
// mode: c++20
// twin: tests/annotations/seq_len_compare.c
// Pins: 0074 item 1 (audit A2r should-fix 3, probe q13): as seq_noexcept_lookalike.c, with a caller that builds the lookalike by hand (`(nq)cerastes_seq_new_(1, 5)`) and passes it to the `pure` function: the function is refused at its parameter (the lookalike never reaches the sequence rules); before the fix the program verified
// Pre-registered from audit A2r (build/m4.5f3/s1/auditor-report-4.md), before any run: the tags and counts are what the audit measured on frozen/a2 for the refused shapes and what the fix (R4a decides the four routines by name alone) is meant to give for the accepted ones; the first run after the fix may correct a tag or a count by hand with the reason here (question 160); only the declaration's line is expected: a further error at the caller's check line, if the run prints one, is a correction to make by hand
#include <cerastes.h>
#include <stddef.h>

typedef int (*nq)(struct cerastes_seq_tag_ *) noexcept;

CERASTES_PURE size_t f1(nq s)  // <- here
    CERASTES_REQUIRES(cerastes_seq_len(s) < 5)
{
  return cerastes_seq_len(s);
}

int user(int k)
    CERASTES_ENSURES(r, r == k)
{
  CERASTES_CHECK(f1((nq)cerastes_seq_new_(1, 5)) == 1);
  return k;
}
