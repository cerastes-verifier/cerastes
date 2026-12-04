// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20
// twin: tests/memory/ptr_spec_range_offset_enumerator_bare_c.c
// Pins: 0065 item 8 ("As built", the offset's type, and the paragraph on a constants-only offset the checker cannot compute; owed pins): in C++20 the BARE enumerator `p + N` (with `enum { N = 1 }`) is rejected as an atom's base offset, by the encoder's rule for an enumeration value as an array index (\"write a cast to an integer type\"); the cast spellings are the checker's and are in ptr_spec_reject_enumerator_offset_casts.cpp (the encoder's error ends the unit first, so they need a file of their own). The same bare `p + N` verifies in C23, which folds the enumerator (ptr_spec_range_offset_enumerator_bare_c.c)
// Pre-registered from record 0065 item 8's "As built" and il-analyst report 17 section 3 before any run: rejected at each marked line in c++20; tag `unsupported_expression`, as ptr_spec_reject_enumerator_offset.cpp (the encoder's text: an enumeration value as an array index)
#include <cerastes.h>

enum { N = 1 };

void bare(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + N, n) && 1 <= n && n <= 100)  // <- here
{
  (void)n;
  p[1] = 0;
}
