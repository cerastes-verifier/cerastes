// expect: rejected cerastes-unsupported_annotation_expression @ L8
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): `cerastes::old(a == b)`, the C++ spelling that wraps the whole comparison: `old` keeps the polarity and the comparison is a STRONG occurrence between two inputs, as the top-level `a == b` of reject_trusted_ptr_cmp_toplevel.c: refused at the comparison. (C has no spelling of it: `cerastes_old` takes a place)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, and nothing else printed | CORRECTED after the first run on frozen/base (question 160): the front end refuses `cerastes::old(a == b)` itself (`cerastes-unsupported_annotation_expression`, "an expression of kind enk_temp_init": `old` takes a place, not a temporary) before the back end and the rule are reached, on frozen/base and on frozen/p alike (il-analyst-663's report 1); the pin keeps the combined outcome, and the polarity of `old` over an input pair is pinned by reject_trusted_ptr_cmp_old_c.c (`cerastes_old(a) == cerastes_old(b)`)
#include <cerastes.h>

void must_equal(char *a, char *b)
    CERASTES_ENSURES(cerastes::old(a == b));  // <- here

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  must_equal(&x[1], &y[0]);
  return 1;
}
