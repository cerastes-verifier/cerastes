// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: the linker defines `_end` itself, and the call goes to its address in place of this
// function: a gcc or clang binary without optimization crashes, while the check was verified.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
#endif
int _end(int x)  // <- here
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int main(void)
{
  int v = _end(3);
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
