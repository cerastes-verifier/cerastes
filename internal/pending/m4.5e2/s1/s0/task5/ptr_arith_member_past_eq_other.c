// expect: error pointer-comparison @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_arith_member_address.c
// Pins: 0028 item 3 and 0065 item 2 (Flips A: the program of the retired pin reject_struct_member_arith.c): &s.x + 1 is one past the member's object and may equal another object's address: pointer-comparison at the comparison with &s.y
// Pre-registered from record 0065 items 2 and 5, before any run
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int past_member(void)
{
  struct S s = {1, 2};
  int *q = &s.x + 1;
  return q == &s.y;  // <- here
}
