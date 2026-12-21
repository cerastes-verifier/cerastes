// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a `?:` condition is a value position: `((a == b) ? r == 1 : r == 0)` reads the comparison's answer as a value; refused at the comparison
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_ENSURES(r, ((a == b) ? r == 1 : r == 0));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
