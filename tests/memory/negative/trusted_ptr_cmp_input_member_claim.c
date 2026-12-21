// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_input_member.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `*q` is 5, not 6
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `through_member`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct S {
  int *q;
};

int *member(struct S s)
    CERASTES_ENSURES(r, r == s.q);

int through_member(void)
    CERASTES_ENSURES(r, r == 6)
{
  int x = 5;
  struct S s = {&x};
  int *q = member(s);
  return *q;  // <- here
}
