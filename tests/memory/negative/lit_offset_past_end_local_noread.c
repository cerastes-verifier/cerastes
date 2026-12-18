// expect: error out-of-bounds @ L10
// expect: frontend-warning pointer_outside_base_object @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_offset.c
// Pins: `const char *p = "abc" + 5;` with no read: forming the pointer is already out of bounds (a one-past-the-end offset would be 4; 5 is two past), so the bound row fails at the initializer even though nothing reads the pointer. The pointer is compared with null so that no front-end warning about an unused variable joins the expectation
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds and the front-end warning at the initializer only
#include <cerastes.h>
int main(void)
{
  const char *p = "abc" + 5;   // <- here
  return p == 0;
}
