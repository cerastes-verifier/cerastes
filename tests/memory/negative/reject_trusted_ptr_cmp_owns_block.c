// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): `owns_block` is not a stated form (a block's size is not the one-past-the-end fact of an operand): `r == (a == b)` beside `owns_block(a) && owns_block(b)` is refused
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

bool same(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(r, cerastes_owns_block(a) && cerastes_owns_block(b) && r == (a == b));  // <- here

int f(void)
{
  int *a = (int *)malloc(sizeof(int));
  int *b = (int *)malloc(sizeof(int));
  if (a == NULL || b == NULL) {
    abort();
  }
  *a = 0;
  *b = 0;
  bool s = same(a, b);
  free(a);
  free(b);
  return s ? 1 : 0;
}
