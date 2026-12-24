// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: the compilers know that the library's `isalpha` has no effect, and drop the call whose
// result is not used, so `g` stays 0 and a clang binary returns 1, while the check was verified.
#include <cerastes.h>

static int g = 0;

#ifdef __cplusplus
extern "C"
#endif
int isalpha(int x)  // <- here
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return 1;
}

int main(void)
{
  g = 0;
  (void)isalpha(65);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}
