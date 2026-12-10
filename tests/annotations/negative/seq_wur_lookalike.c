// expect: rejected cerastes-pure_function @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_len_compare.c
// Pins: 0074 item 1 (audit A4r, probe n10): `int (*)(struct cerastes_seq_tag_ *) __attribute__((warn_unused_result))` is the header's routine shape with one more function-type property, so it is not `cerastes_seq(int)`: `seq_shape` refuses the property and the parameter stays an ordinary function pointer (as seq_lookalike_const.c and seq_noexcept_lookalike.c: `pure_function`) at the function that has it; before the fix it was accepted as a sequence
// Pre-registered from audit A4r (build/m4.5f3/s1/auditor-report-5.md, probes audit-a4r/new/n10_wur_ptr.c, n11_nodiscard_xx.c), before any run: the tag and line are what the audit measured on frozen/a4
#include <cerastes.h>
#include <stddef.h>

typedef int (*T)(struct cerastes_seq_tag_ *) __attribute__((warn_unused_result));

CERASTES_PURE size_t f1(T s)  // <- here
    CERASTES_REQUIRES(cerastes_seq_len(s) < 5)
{
  return cerastes_seq_len(s);
}
