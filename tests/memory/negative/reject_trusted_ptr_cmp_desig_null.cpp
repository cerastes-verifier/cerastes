// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20
// twin: tests/memory/trusted_ptr_cmp_order_chain.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): an ordering designation whose input parameter has no atom in the `requires`: `ensures(r, p <= r)` with `p == nullptr`: with a null `p` and a null result C++'s answer is true (two null pointers satisfy `<=`), the model's false (the ordering says non-null), so the caller proves anything (Audit P B2a)
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, C++ only (the form needs `nullptr` or `cerastes::old`), and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *id(char *p)
    CERASTES_ENSURES(r, p <= r);  // <- here

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(nullptr);
  (void)q;
  return 1;
}
