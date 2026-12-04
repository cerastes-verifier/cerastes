// expect: rejected cerastes-unsupported_annotation @ L10
// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 items 1 and 8 (the encoder agent's fail-closed reading of a converted constant, kept by the advisor): an atom's base offset that is a negated or converted constant, `owns_range(p + (unsigned)-1, n)` and `owns_range(p + -1u, n)`, is rejected at its C line as a negative constant offset (M8). THE MESSAGE NAMES A NEGATIVE CONSTANT ALTHOUGH THE VALUE IS A LARGE UNSIGNED ONE (4294967295): the reading is fail closed (a converted negative constant is refused as the negative constant it came from). A file of its own so that the first accepted spelling does not mask the other (ptr_spec_reject_negative_constants.c's rows are probe-confirmed)
// Pre-registered from the encoder agent's reading (task of test-mutator-8), before any run: rejected at each marked line. UNSURE: the tag (unsupported_annotation, as the rows of ptr_spec_reject_negative_constants.c for an atom's offset), whether EDG folds `(unsigned)-1` and `-1u` to one constant and which stage refuses it (not seen by me; the rows are the briefing's), and the text, which says "negative constant"
#include <cerastes.h>

int unsigned_cast(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (unsigned)-1, n))  // <- here
{
  (void)p;
  return 0;
}

int unsigned_literal(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + -1u, n))  // <- here
{
  (void)p;
  return 0;
}
