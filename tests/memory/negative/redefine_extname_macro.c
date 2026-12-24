// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: gcc and clang expand the macro `F` in `#pragma redefine_extname`, so the calls of `one` reach
// `two` and a binary built with a definition of `one` in another file returns 1 from `main`; the front end reads the name `F`,
// which it renames no entity by.  Every `#pragma redefine_extname` is refused, at the pragma.
#include <cerastes.h>

int one(void)
    CERASTES_ENSURES(r, r == 1);
int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
#define F one
#pragma redefine_extname F two
int main(void)
{
  int x = one();
  CERASTES_CHECK(x == 1);
  return x == 1 ? 0 : 1;
}
