// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_req_strong.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): req_ne.c: the trusted `requires` is the mirror image: a caller proves the model's reading and the function relies on C's, so a WEAK occurrence (`requires(a != b)`) is the hole (`differ(&x[1], &y[0])` verifies, and a real `return a != b;` may return 0): refused at the comparison
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

int differ(char *a, char *b)
    CERASTES_REQUIRES(a != b)  // <- here
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return differ(&x[1], &y[0]);
}
