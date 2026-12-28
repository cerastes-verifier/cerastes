// expect: rejected cerastes-unsupported_expression @ L9
// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L16
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C1 (b), (d), (f): `true` as the value of an enumerator of a fixed type is no carried literal (the fork carries integer and character literals): refused at the enumerator, at the one that counts from it and at a use (`main` accepts this correct program: fail closed)
#include <cerastes.h>

enum class G : unsigned char {
  A = true,  // <- here
  B  // <- here
};

int of_the_enumerator()
    CERASTES_ENSURES(r, r == 1)
{
  return static_cast<int>(G::A);  // <- here
}
