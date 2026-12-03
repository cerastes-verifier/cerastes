// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L28
// mode: c23, c++20
// twin: tests/memory/ptr_arith_copy_sub.c
// Pins: 0065 item 2 (question 480): a structure copy from *(p - k) or from *(p + k) (the Add form too: copy_add), whose structure has an array member is rejected at its C line (unsupported_expression, fail closed; the audit's finding 2: the Viper of the copy is refused by the lint), while the same copy of a structure with no array member (tests/memory/ptr_arith_copy_sub.c) and the subscript form p[-1] verify
// Pre-registered from question 480 and the auditor's probe t_arrmember_copy_sub_ok.c (its program, now rejected), before any run on the next joined build: rejected
#include <cerastes.h>

struct Q {
  int a[2];
  int k;
};

int copy_array_member(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v + 1;
  struct Q t = *(p - 1);  // <- here
  return t.a[1];
}

int copy_add(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v;
  struct Q w = *(p + 1);  // <- here
  return w.a[1];
}
