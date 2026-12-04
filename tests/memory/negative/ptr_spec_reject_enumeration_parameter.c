// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_folded.c
// Pins: 0065 item 8 ("As built", the offset's type; owed pin): an enumeration PARAMETER as an atom's base offset, `owns_range(p + e, n)` with `enum E e`, is rejected in both modes at its C line (an offset of enumeration type is not an integer the encoder reads: the rule for an enumeration value as an index); the same offset written as an `int` parameter `k` is accepted (the shape line's `0 <= k` guards it: ptr_spec_range_offset_var.c)
// Pre-registered from record 0065 item 8's "As built" ("an enumeration parameter is refused in both (pinned)") before any run: rejected at the marked line in both modes; first run: matched, tag `unsupported_expression`, the atom's line (the encoder's text, an enumeration value as an index)
#include <cerastes.h>

enum E { A, B, C };

void from_enum(int *p, enum E e, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + e, n) && 1 <= n && n <= 100)  // <- here
{
  (void)e;
  (void)n;
  p[0] = 0;
}
