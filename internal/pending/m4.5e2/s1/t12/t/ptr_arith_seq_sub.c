// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 3 and audit round A finding 4 (sequencing over a Sub element): *(s.b - n) with n == -1 read beside a write of a DIFFERENT element in one expression, over an array member and over a row of a matrix: the places differ, so there is no unsequenced row (the twin ptr_arith_seq_sub_bad.c writes the same element)
// Pre-registered from the auditor's probes q_seq_member_sub_direct_bad.c and q_seq_row_sub_bad.c with the write moved to the other element (the q_seq_sub_local_ok.c shape), before any run on the next joined build: verifies
#include <cerastes.h>

struct S {
  int x;
  int b[2];
};

int member_distinct(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct S s = {0, {0, 0}};
  int n = -1;
  return *(s.b - n) + (s.b[0] = 5);
}

int row_distinct(void)
    CERASTES_ENSURES(r, r == 5)
{
  int m[2][2] = {{0, 0}, {0, 0}};
  int n = -1;
  return *(m[1] - n) + (m[1][0] = 5);
}
