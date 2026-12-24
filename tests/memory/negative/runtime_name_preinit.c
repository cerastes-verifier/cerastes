// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: glibc's start-up looks `_dl_audit_preinit` up in the program and calls it before `main`,
// so `g` is 1 and a gcc or clang binary returns 1, while the check of 0 was verified.
#include <cerastes.h>

static int g = 0;

#ifdef __cplusplus
extern "C"
#endif
int _dl_audit_preinit(int x)  // <- here
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  g = 1;
  (void)x;
  return 0;
}

int main(void)
{
  int v = g;
  CERASTES_CHECK(v == 0);
  return v == 0 ? 0 : 1;
}
