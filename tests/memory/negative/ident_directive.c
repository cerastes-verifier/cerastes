// expect: rejected cerastes-unsupported_declaration @ L28
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 836: gcc copies the string of `#ident` into the assembler's text, so a quote in it lets any
// directive follow: here the `static` function `count` gets the external name `pub`, under which the other file calls it back.
// That file is `int pub(int); void tick(void) { pub(1); }`: the call sets `n` to 8 between the two lines of `count` around
// `tick`, and a binary built by gcc without optimization fails the check in C.  Every `#ident` is refused, at the directive.
#include <cerastes.h>

void tick(void)
    CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  tick();
  CERASTES_CHECK(n == 7);
  return n;
}
int main(void)
{
  return count(0) == 7 ? 0 : 1;
}
#ident "x\"\n\t.globl pub\n\t.set pub, count\n\t.ident \"y"
