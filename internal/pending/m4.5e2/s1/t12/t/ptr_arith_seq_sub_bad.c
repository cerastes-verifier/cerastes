// expect: error unsequenced @ L19
// expect: error unsequenced @ L26
// expect: error unsequenced @ L33
// mode: c23, c++20
// twin: tests/memory/ptr_arith_seq_sub.c
// Pins: 0065 item 3 and audit round A finding 4 (sequencing over a Sub element): *(s.b - n) with n == -1 is s.b[1], read beside a write of s.b[1] in one expression: unsequenced through the lowering's place-inequality row, for an array member addressed directly (s.b - n), the same through a pointer (q = s.b + 1, *(q - 1) beside s.b[0] = 5), and a row of a matrix (m[1] - n beside m[1][1] = 5, arithmetic on an int * that the row decays to, not row-pointer arithmetic); both modes (the audit's 13 probes)
// Pre-registered from the auditor's probes q_seq_member_sub_direct_bad.c, q_seq_member_sub_bad.c and q_seq_row_sub_bad.c (unsequenced at the return line, both modes, on e2-a01), before any run on the next joined build
#include <cerastes.h>

struct S {
  int x;
  int b[2];
};

int member_direct(void)
{
  struct S s = {0, {0, 0}};
  int n = -1;
  return *(s.b - n) + (s.b[1] = 5);  // <- here
}

int member_via_pointer(void)
{
  struct S s = {0, {0, 0}};
  int *q = s.b + 1;
  return *(q - 1) + (s.b[0] = 5);  // <- here
}

int row_direct(void)
{
  int m[2][2] = {{0, 0}, {0, 0}};
  int n = -1;
  return *(m[1] - n) + (m[1][1] = 5);  // <- here
}
