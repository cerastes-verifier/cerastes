// expect: rejected cerastes-pure_function @ L11
// mode: c++20
// twin: tests/annotations/seq_len_compare.c
// Pins: 0074 item 1 (audit A4r, probe n11): the same lookalike spelled with the C++ attribute `[[gnu::warn_unused_result]]` on the function type (C++20 only): refused at the function that has the parameter, `pure_function`
// Pre-registered from audit A4r (build/m4.5f3/s1/auditor-report-5.md, probes audit-a4r/new/n10_wur_ptr.c, n11_nodiscard_xx.c), before any run: the tag and line are what the audit measured on frozen/a4
#include <cerastes.h>
#include <stddef.h>

typedef int fnT [[gnu::warn_unused_result]] (struct cerastes_seq_tag_ *); typedef fnT* T;

CERASTES_PURE size_t f1(T s)  // <- here
    CERASTES_REQUIRES(cerastes_seq_len(s) < 5)
{
  return cerastes_seq_len(s);
}
