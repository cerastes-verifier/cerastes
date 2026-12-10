// expect: rejected cerastes-spec_call_in_code @ L21
// mode: c23, c++20
// twin: tests/annotations/seq_typeof_nested.c
// Pins: 0074 item 2 (the excused sub-expressions are scanned again): a hand-written cast whose typeof is at the wrong position, nested inside the operand of a macro's own expansion (`cerastes_seq_take` of it): the rescan excuses only what is at the call's operand position, so the inner copy is refused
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

void hand_nested(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_take((__typeof__(tbl()))cerastes_seq_op_(2, tbl(), 1), 1)) == 1);  // <- here
}
