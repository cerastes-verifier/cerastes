// expect: error out-of-bounds @ L11
// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_assign.c
// Pins: `const char *p = "abc"; p = p + 5;` then `*p`: the same bound row on a pointer arithmetic assignment (no warning from EDG here: the offset is not a constant expression of a literal), and the read has no permission
// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for "abc"[4] and the string-argument site): out-of-bounds at the assignment, permission at the read
#include <cerastes.h>
int main(void)
{
  const char *p = "abc";
  p = p + 5;   // <- here
  char c = *p;   // <- here
  return c - c;
}
