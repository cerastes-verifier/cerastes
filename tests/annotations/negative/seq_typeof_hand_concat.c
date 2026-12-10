// expect: rejected cerastes-spec_call_in_code @ L21
// mode: c23, c++20
// twin: tests/annotations/seq_typeof_concat.c
// Pins: 0074 item 2 (shape (b)): a hand-written `(__typeof__(1 ? (tbl()) : (tbl())))cerastes_seq_op_(0, tbl(), tbl())` in a `check`: the conditional's second and third operands are not at the positions of the call's second and third operands: refused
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

void hand_concat(void)
{
  CERASTES_CHECK(cerastes_seq_len((__typeof__(1 ? (tbl()) : (tbl())))cerastes_seq_op_(0, tbl(), tbl())) == 6);  // <- here
}
