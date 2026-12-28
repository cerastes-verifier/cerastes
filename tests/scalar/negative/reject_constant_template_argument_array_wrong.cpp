// expect: rejected cerastes-unsupported_expression @ L8
// twin: tests/scalar/sizeof_member_forms.c
// Pins: record 0084 C3 (the template arm): a type named with a template argument whose expression the front end did not keep, `std::array<char, 5>`, beside a
// verified function is refused. No claim can hold a wrong value here: the program is correct and the refusal is the gate's
#include <array>
#include <cerastes.h>

using A5 = std::array<char, 5>;  // <- here

int one()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
