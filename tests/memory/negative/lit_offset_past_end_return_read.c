// expect: error out-of-bounds @ L12
// expect: frontend-warning pointer_outside_base_object @ L12
// expect: error null-dereference @ L17
// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/lit_returned_unread.c
// Pins: `return "abc" + 5;` from a function, read by its caller (`*f()`): the offset forms the pointer out of bounds at the return, and the caller's read of the result has neither permission nor a non-null result
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds and the front-end warning at the return, null-dereference and permission at the caller's read
#include <cerastes.h>
const char *f(void)
{
  return "abc" + 5;   // <- here
}

int main(void)
{
  char c = *f();   // <- here
  return c - c;
}
