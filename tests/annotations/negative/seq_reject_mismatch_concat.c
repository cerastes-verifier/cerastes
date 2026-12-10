// expect: rejected incompatible_operands @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2 (the reader types every operand itself): `cerastes_seq_concat` of sequences of different element types is refused by EDG already, from the macro's cast type `__typeof__(1 ? (a) : (b))` (two function pointer types)
// Split from seq_reject_mistype_pair.c before its first run (question 160, edg-backend report 5): EDG's own error comes first and ends the run before the back end, so this form needs a file of its own; the diagnostic is EDG's, `rejected` in both modes (C only warns, verify mode makes it an error, as tests/memory/negative/reject_incompatible_compare.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(long) mix_concat(cerastes_seq(long) a, cerastes_seq(int) b, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return cerastes_seq_concat(a, b);  // <- here
}
