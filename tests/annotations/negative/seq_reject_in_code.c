// expect: rejected cerastes-spec_call_in_code @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (a sequence expression in code: `spec_call_in_code`): a sequence operation in an ordinary body is refused
// Pre-registered from record 0074 (Part A), before any run: one rejection `spec_call_in_code` at the call (the macro expands to one call of a specification function)
#include <cerastes.h>
#include <stddef.h>

void in_code(void)
{
  (void)cerastes_seq_empty(int);  // <- here
}
