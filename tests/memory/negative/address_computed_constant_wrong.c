// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/address_written_forms.c
// Pins: question 2020: a conditional of constants picks the address: refused though every compiler picks the same (fail closed), in both modes
#include <cerastes.h>

static int g;
static int h;

static int* P = 1 ? &g : &h;  // <- here

int main(void)
{
  CERASTES_CHECK(P == &g);
  return P != &g;
}
