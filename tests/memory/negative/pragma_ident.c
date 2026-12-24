// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 836: `#pragma ident` is refused as `#ident` is (ident_directive.c), though neither gcc nor clang
// was seen to act on it.
#include <cerastes.h>

int main(void)
#pragma ident "x"
{
  return 0;
}
