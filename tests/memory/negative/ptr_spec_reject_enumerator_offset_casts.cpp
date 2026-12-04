// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L19
// mode: c++20
// twin: tests/memory/ptr_spec_range_offset_enumerator_bare_c.c
// Pins: 0065 item 8 ("As built", the offset's type, and the paragraph on a constants-only offset the checker cannot compute; owed pins; the bare spelling is ptr_spec_reject_enumerator_offset_bare.cpp): in C++20 the CAST spellings of an enumerator as an atom's base offset are rejected: `p + (int)N` and `p + static_cast<int>(N)` (they verified before the constants-only rule; now the checker refuses them, its evaluator giving no value for an enumerator under a cast). One row per spelling, at the atom's line. The same bare `p + N` verifies in C23, which folds the enumerator (ptr_spec_range_offset_enumerator_bare_c.c)
// Pre-registered from record 0065 item 8's "As built" and il-analyst report 17 section 3 before any run: rejected at each marked line in c++20; first run: matched in c++20, tag `unsupported_expression` (the checker's constants-only refusal), each atom's line
#include <cerastes.h>

enum { N = 1 };

void cast_c(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + (int)N, n) && 1 <= n && n <= 100)  // <- here
{
  (void)n;
  p[1] = 0;
}

void cast_cxx(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + static_cast<int>(N), n) && 1 <= n && n <= 100)  // <- here
{
  (void)n;
  p[1] = 0;
}
