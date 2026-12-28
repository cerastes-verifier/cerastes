// expect: rejected cerastes-unsupported_declaration @ L10
// expect: rejected cerastes-unsupported_attribute @ L13
// The refusal is today's own: a struct with a constructor (M7) and the attribute `explicit(..)` (decision 0011 item 7); no reader of the constant is reached
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 "Half B's duties": `explicit(sizeof(int) == 4)` keeps a constant; the refusal of this program was only read
// NOT CONFIRMED (no encoder build): the diagnostic is expected to be a refusal of the constructor, not yet seen; the line is pre-registered
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

struct S
{
  int x;
  explicit(sizeof(int) == 4) S(int v) : x(v) {}  // <- here
};

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  S s(1);
  return s.x;
}
