// expect: rejected cerastes-sequence @ L17
// expect: rejected cerastes-sequence @ L23
// expect: rejected cerastes-sequence @ L29
// expect: rejected cerastes-sequence @ L35
// expect: rejected cerastes-sequence @ L41
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2: an integer where a sequence belongs, and a non-integer (a pointer, a double, a sequence) where an element or an index belongs
// Pre-registered from record 0074 (Part A), before any run: six rejections `sequence` at the return lines (`cerastes_seq_of(int)` with no element is a syntax error of the macro itself, not pinned here)
// Corrected before its first run (question 160, edg-backend report 5): `cerastes_seq_concat(a, n)` is EDG's own `incompatible_operands` and ended the run before the back end; it is now seq_reject_concat_integer.c, and the five lines that remain are the reader's `sequence`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t len_of_integer(int n)
    CERASTES_REQUIRES(0 <= n)
{
  return cerastes_seq_len(n);  // <- here
}

CERASTES_PURE cerastes_seq(int) pointer_element(int *p, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_of(int, p);  // <- here
}

CERASTES_PURE cerastes_seq(int) double_element(int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_of(int, 1.5);  // <- here
}

CERASTES_PURE cerastes_seq(int) sequence_element(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_of(int, s);  // <- here
}

CERASTES_PURE int double_index(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_at(s, 1.5);  // <- here
}
