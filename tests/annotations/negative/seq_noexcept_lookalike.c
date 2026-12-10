// expect: rejected cerastes-pure_function @ L11
// mode: c++20
// twin: tests/annotations/seq_len_compare.c
// Pins: 0074 item 1 (audit A2r should-fix 3, probe q07): in C++17 and later `int (*)(struct cerastes_seq_tag_ *) noexcept` is another type than the header's routine type, so a parameter of it is not `cerastes_seq(int)`: `seq_shape` refuses a routine type with an exception specification and the parameter stays an ordinary function pointer (as seq_lookalike_const.c: `pure_function`, "a parameter has a type a contract cannot hold") at the function that has it (C++20 only: `noexcept` is not C)
// Pre-registered from audit A2r (build/m4.5f3/s1/auditor-report-4.md), before any run: the tags and counts are what the audit measured on frozen/a2 for the refused shapes and what the fix (R4a decides the four routines by name alone) is meant to give for the accepted ones; the first run after the fix may correct a tag or a count by hand with the reason here (question 160); the tag is the one seq_lookalike_const.c has, to be confirmed (the plan allowed `sequence`)
#include <cerastes.h>
#include <stddef.h>

typedef int (*nq)(struct cerastes_seq_tag_ *) noexcept;

CERASTES_PURE size_t f1(nq s)  // <- here
    CERASTES_REQUIRES(cerastes_seq_len(s) < 5)
{
  return cerastes_seq_len(s);
}
