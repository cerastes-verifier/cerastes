// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: gcc and clang know `abs`, so the call in `clamp` computes the absolute value and not what
// this definition returns: `clamp(-3)` is 3 in a gcc or clang binary without optimization, which returns 1, while the check
// of 0 was verified.  (The C binaries; in C++ with C linkage clang++ does the same.)  A correct definition of `abs` is
// refused too: the rule goes by the name.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
#endif
int abs(int x)  // <- here
    CERASTES_ENSURES(r, r == (x < 0 ? 0 : x))
{
  return x < 0 ? 0 : x;
}

int clamp(int x)
    CERASTES_ENSURES(r, r >= 0 && (x > 0 || r == 0))
{
  return abs(x);
}

int main(void)
{
  int v = clamp(-3);
  CERASTES_CHECK(v == 0);
  return v == 0 ? 0 : 1;
}
