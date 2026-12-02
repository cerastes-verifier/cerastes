// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L27
// mode: c23, c++20
// twin: tests/memory/ptr_step_struct.c
// Pins: 0065 item 6 (audit round B, finding 5 (f); the owner's questions 481 to 483): two operand refusals at an update. A pointer to a structure with an owning member stepped (bp++): 'an element of a pointer to a structure with an owning or ref_to_uninit member, at any depth (M4.8, decision 0064 item 2)' (the auditor's rej2.c L31, measured on e2-jb1: unsupported_expression); and an enumeration value as the operand of p += e (enum_op.c L17: 'an enumeration value added to or subtracted from a pointer (write a cast to an integer type)', unsupported_expression)
// Pre-registered from the auditor's probes rej2.c and enum_op.c (measured on e2-jb1: both rejected, both modes), before any run on the recomposed joined build: rejected
#include <cerastes.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

enum E { E0, E1, E2 };

void owning_member_struct_step(struct buf *bp)
{
  bp++;
}

int enum_operand(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  enum E e = E1;
  p += e;
  return *p;
}
