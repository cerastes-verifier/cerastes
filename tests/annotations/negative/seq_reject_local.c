// expect: rejected cerastes-sequence @ L13
// expect: rejected cerastes-sequence @ L18
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (home M8; a ghost local is Part G's, inside the attribute): an ordinary local of sequence type is refused, with an initializer that is no sequence operation (`= 0`) and with none
// Pre-registered from record 0074 (Part A), before any run: two rejections `sequence`, one per declaration
// Corrected before its first run (question 160, edg-backend report 5): the first version initialized the local with `cerastes_seq_empty(int)`, a call in code that gives `spec_call_in_code` (now seq_reject_local_initializer.c); these declarations give `sequence`. `[[maybe_unused]]` keeps EDG's own warnings (#549, #550: an unused or uninitialized variable, in different modes) off the run; the back-end behaviour of this exact spelling was measured by the edg-backend with `(void)s;` instead (build/m4.5f3/s1/edg-backend/a2/loc.c)
#include <cerastes.h>
#include <stddef.h>

void local_with_initializer(void)
{
  [[maybe_unused]] cerastes_seq(int) s = 0;  // <- here
}

void local_without_initializer(void)
{
  [[maybe_unused]] cerastes_seq(int) t;  // <- here
}
