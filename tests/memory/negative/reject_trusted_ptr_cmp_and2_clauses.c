// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the chain rule across two `ensures` clauses: `r == a` and `r == b` are two designations of the result whose nearest common position is the root conjunction of the clauses: refused (at the second designation; the first run says which line)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stddef.h>

char *same_ptr(char *a, char *b)
    CERASTES_ENSURES(r, r == a)
    CERASTES_ENSURES(r, r == b);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = same_ptr(&x[1], &y[0]);
  if (q != 0) {
    return 1;
  }
  return 0;
}
