// expect: error permission @ L15
// mode: c++20
// twin: tests/memory/result_value.c
// Pins: 0040 item 2 (re-audit of audit round 2's B1): static_cast to const int * in an ensures (the C++ spelling of the cast): rejected.  Since record 0078 item 3 (S15, question 1522): the conversion or comparison across `const` is accepted and the write fails
#include <cerastes.h>
#include <stddef.h>

int *unconst(const int *v)
    CERASTES_ENSURES(r, static_cast<const int *>(r) == v);

int f()
{
  const int c = 1;
  int *p = unconst(&c);
  *p = 2;
  CERASTES_CHECK(c == 2);
  return 0;
}
