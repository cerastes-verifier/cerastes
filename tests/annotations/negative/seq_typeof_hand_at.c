// expect: rejected cerastes-spec_call_in_code @ L21
// mode: c23, c++20
// twin: tests/annotations/seq_typeof_at.c
// Pins: 0074 item 2 (shape (c)): a hand-written `*(__typeof__((tbl())(0)) const*)cerastes_seq_at_((cerastes_seq_any_)(tbl()), 0)` in a `check`: the typeof's callee operand is not at the position of the sequence operand: refused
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

void hand_at(void)
{
  CERASTES_CHECK((*(__typeof__((tbl())(0)) const*)cerastes_seq_at_((cerastes_seq_any_)(tbl()), 0)) == 5);  // <- here
}
