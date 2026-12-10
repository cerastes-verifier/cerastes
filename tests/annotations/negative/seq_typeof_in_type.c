// expect: rejected cerastes-spec_call_in_code @ L19
// mode: c23, c++20
// twin: tests/annotations/seq_typeof_drop.c
// Pins: 0074 item 2: `__typeof__(tbl())` in a parameter's type, not under a cerastes attribute's argument: refused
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

void in_type(__typeof__(tbl()) y)  // <- here
{
  (void)y;
}
