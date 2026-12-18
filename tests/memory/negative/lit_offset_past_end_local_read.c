// expect: error out-of-bounds @ L11
// expect: frontend-warning pointer_outside_base_object @ L11
// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_offset.c
// Pins: `const char *p = "abc" + 5;` then a read `*p`: the constant offset 5 is past the end of the four-cell literal (cells 0 to 3, the end at 4): the bound row of the offset forms the pointer out of bounds at the initializer, and the read has no permission (the pointer is not one past the end either); EDG warns #170 on the offset
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds and the front-end warning at the initializer, permission at the read
#include <cerastes.h>
int main(void)
{
  const char *p = "abc" + 5;   // <- here
  char c = *p;   // <- here
  return c - c;
}
