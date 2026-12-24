// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: clang knows `realloc`, so it takes the result for a new block and not for what this
// definition returns: a clang binary with optimization returns 1, while the checks were verified.
#include <cerastes.h>

static int g = 0;

#ifdef __cplusplus
extern "C"
#endif
int* realloc(int* p, unsigned long n)  // <- here
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 1 && r == nullptr)
{
  g = 1;
  (void)n;
  return nullptr;
}

int main(void)
{
  g = 0;
  int* q = realloc(nullptr, 4UL);
  CERASTES_CHECK(g == 1);
  CERASTES_CHECK(q == nullptr);
  return g == 1 && q == nullptr ? 0 : 1;
}
