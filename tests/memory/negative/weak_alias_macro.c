// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: clang expands a macro in `#pragma weak`, so `#pragma weak A` with `A` as `pub = count` gives the
// `static` function `count` the name `pub`; the front end reads the one name `A`
#include <cerastes.h>
#define A pub = count

static int count(void)
{
  return 7;
}
#pragma weak A
int main(void)
{
  int r = count();
  CERASTES_CHECK(r == 7);
  return 0;
}
