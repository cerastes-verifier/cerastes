// expect: rejected cerastes-unsupported_declaration @ L11
// expect: rejected cerastes-unsupported_declaration @ L12
// expect: frontend-warning not_found_on_pack_alignment_stack @ L12
// mode: c23, c++20
// twin: tests/memory/struct_local.c
// Pins: 0076 item 8, question 833: no macro: a `pop` of a name that is not on the stack leaves the packing in clang and pops it
// in gcc and in the front end.  Built by clang, `sizeof(struct s)` is not the 24 that the front end lays out, and `main`
// returns 1.
#include <cerastes.h>

#pragma pack(push, 1)
#pragma pack(pop, nothere)

struct s {
  char a;
  int b;
  char c;
  long d;
};

int main(void)
{
  unsigned long n = sizeof(struct s);
  CERASTES_CHECK(n == 24);
  return n == 24 ? 0 : 1;
}
