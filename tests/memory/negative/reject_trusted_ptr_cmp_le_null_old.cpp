// expect: rejected cerastes-unsupported_expression @ L9
// mode: c++20
// twin: tests/memory/trusted_ptr_cmp_order_weak.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): a VALUE ordering of an input against its own `old`: `r == (p <= old(p))` with `p == nullptr`: C++ says true (two null pointers satisfy `<=`), the model false; same-root applies to `==` and `!=` only (Audit P B2b)
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, C++ only (the form needs `nullptr` or `cerastes::old`), and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>

bool le(char *p)
    CERASTES_ENSURES(r, r == (p <= cerastes::old(p)));  // <- here

int f()
    CERASTES_ENSURES(r, r == 0)
{
  bool s = le(nullptr);
  if (s) {
    return 1;
  }
  return 0;
}
