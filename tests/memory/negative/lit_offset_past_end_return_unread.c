// expect: error out-of-bounds @ L11
// expect: frontend-warning pointer_outside_base_object @ L11
// expect: error lifetime @ L16
// mode: c23, c++20
// twin: tests/memory/lit_returned_unread.c
// Pins: `return "abc" + 5;` whose caller does not read it: the out-of-bounds offset is reported at the return, and the caller's use of the result is a lifetime error (the pointer is not valid)
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds and the front-end warning at the return, lifetime at the caller's use
#include <cerastes.h>
const char *f(void)
{
  return "abc" + 5;   // <- here
}

int main(void)
{
  const char *p = f();   // <- here
  return p == 0;
}
