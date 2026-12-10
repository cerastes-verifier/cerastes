// expect: rejected cerastes-spec_call_in_code @ L21
// mode: c23, c++20
// twin: tests/annotations/seq_typeof_drop.c
// Pins: 0074 item 2 (shape (a), the constant 2): the same as seq_typeof_hand_take.c for the `_drop` constant
// Pre-registered from record 0074 item 2 ("The typeof copies"), before any run: one rejection `spec_call_in_code` at the marked line (EDG prints one error per source line); the front end stops the run before the encoder
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

CERASTES_PURE cerastes_seq(int) same(cerastes_seq(int) s)
{
  return s;
}

void hand_drop(void)
{
  CERASTES_CHECK(cerastes_seq_len((__typeof__(tbl()))cerastes_seq_op_(2, tbl(), 1)) == 2);  // <- here
}
