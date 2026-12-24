// expect: rejected cerastes-unsupported_declaration @ L9
// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/struct_local.c
// Pins: 0076 item 8, question 833: gcc does not expand a macro in `#pragma pack`, the front end and clang do.  Built by gcc,
// `sizeof(struct s)` is not the 24 that the front end lays out, and `main` returns 1.  Every `#pragma pack` is refused.
#include <cerastes.h>

#pragma pack(1)
#define Z 0
#pragma pack(Z)

struct s {
  char a;
  int b;
  char c;
  long d;
};

int main(void)
{
  unsigned long n = sizeof(struct s);
  CERASTES_CHECK(n == 24);
  return n == 24 ? 0 : 1;
}
