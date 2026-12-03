// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 and 0028 item 3: the address of a member plus one is formed (one past the member's object) and compared or subtracted with the member's own address: the same object, so the rows pass (the program of the retired pin reject_struct_member_arith.c compares it with another member: negative/ptr_arith_member_past_eq_other.c)
// Pre-registered from record 0065 items 2 and 4, before any run: verifies
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int one_past_member(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.x + 1;
  return (int)(q - p);
}

int same_object(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {1, 2};
  int *q = &s.x + 1;
  return q == &s.x + 1;
}
