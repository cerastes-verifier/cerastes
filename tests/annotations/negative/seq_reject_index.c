// expect: rejected expr_not_object_pointer @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2 (`[]` on a sequence): a subscript of a pointer to a function type is EDG #852, expression must be a pointer to a complete object type
// Split from seq_reject_operators.c before its first run (question 160, edg-backend report 5): EDG's own error comes first and ends the run before the back end, so this form needs a file of its own; the diagnostic is EDG's, `rejected` in both modes (C only warns, verify mode makes it an error, as tests/memory/negative/reject_incompatible_compare.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool op_index(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return s[0] == 0;  // <- here
}
