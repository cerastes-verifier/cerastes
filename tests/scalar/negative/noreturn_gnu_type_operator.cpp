// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), the attribute on an operator, which is named without its name: refused at the declaration.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cerastes.h>

struct S
{
  int v;
};
__attribute__((noreturn)) void operator+(S, int);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
