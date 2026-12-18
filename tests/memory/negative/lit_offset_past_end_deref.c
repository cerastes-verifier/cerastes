// expect: error out-of-bounds @ L11
// expect: error permission @ L11
// expect: frontend-warning pointer_outside_base_object @ L11
// mode: c23, c++20
// twin: tests/memory/lit_subscript_const.c
// Pins: `char c = *("abc" + 5);`: the read of a literal at a constant offset past its end, as one expression: the bound row fails (one report for the offset and the read) and the read has no permission
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds, permission and the front-end warning, all at the line (probed: one out-of-bounds report for the offset and the read together)
#include <cerastes.h>
int main(void)
{
  char c = *("abc" + 5);   // <- here
  return c - c;
}
