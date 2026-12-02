// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6 (audit round B, finding 5 (f)): a pointer to a STRUCTURE stepped over a local array of structures (an element is a structure of two scalars): p++ to the second element and p->y read, and p += 2 (one past the end) stepped back; the twin is tests/memory/negative/ptr_step_struct_wrong.c; the structures whose element cannot be stepped (an owning member) are refused in ptr_step_reject_operands.c
// Pre-registered from the auditor's probe sp_step.c (its ok function verifies; step_struct_back is not probed), before any run on the recomposed joined build: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int step_struct_ptr(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p++;
  return p->y;
}

int step_struct_back(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p += 2;
  p--;
  return p->x;
}
