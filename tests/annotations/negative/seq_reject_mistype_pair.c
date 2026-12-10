// expect: rejected cerastes-sequence @ L14
// expect: rejected cerastes-sequence @ L20
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2 (the reader types every operand itself; the header passes them through `...`): operands of different element types, a sequence where an integer belongs
// Pre-registered from record 0074 (Part A), before any run: five rejections `sequence` at the return lines (a `?:` of two function-pointer types may be refused by EDG first: question 160)
// Corrected before its first run (question 160, edg-backend report 5): the three pairs of differently typed operands (`_concat`, `==`, `?:`) are EDG's own `incompatible_operands` and ended the run before the back end; they are now seq_reject_mismatch_{concat,equal,cond}.c, and the two lines that remain (a sequence as the count of `_take` and as the index of `_at`) are the reader's `sequence`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) sequence_count(cerastes_seq(int) a, cerastes_seq(int) b, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_take(a, b);  // <- here
}

CERASTES_PURE int sequence_index(cerastes_seq(int) a, cerastes_seq(int) b, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_at(a, b);  // <- here
}
