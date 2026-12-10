// expect: rejected cerastes-spec_call_in_code @ L21
// mode: c23, c++20
// twin: tests/annotations/seq_typeof_take.c
// Pins: 0074 item 2: `__typeof__(tbl())` written in code keeps a call of a `pure` function as the expression of a type: only the sequence macros' own copies are excused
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

int in_code(void)
{
  __typeof__(tbl()) v = 0;  // <- here
  return v == 0;
}
