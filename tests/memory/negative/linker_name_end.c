// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: the linker defines `_end` itself, and its value replaces this array: a gcc or clang binary
// without optimization reads something else than 8 and returns 1, while the check was verified.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
#endif
const int _end[2] = {7, 8};  // <- here

static int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 7 + i)
{
  return _end[i];
}

int main(void)
{
  int v = get(1);
  CERASTES_CHECK(v == 8);
  return v == 8 ? 0 : 1;
}
