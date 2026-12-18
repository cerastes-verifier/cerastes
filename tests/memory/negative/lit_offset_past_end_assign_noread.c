// expect: error out-of-bounds @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_assign.c
// Pins: `p = p + 5` with no read: the bound row alone fails at the assignment
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds at the assignment only
#include <cerastes.h>
int main(void)
{
  const char *p = "abc";
  p = p + 5;   // <- here
  return p == 0;
}
