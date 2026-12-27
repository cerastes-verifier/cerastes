// expect: error postcondition @ L19
// twin: tests/scalar/constant_written_through_macros.cpp
// Pins: record 0020, question 1614: the twin: the label that a macro writes is read, and `Letter::B` takes its case
#include <cerastes.h>

enum class Letter { A, B };
#define LETTER_CASE(x) case Letter::x

int case_from_a_macro(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  switch (static_cast<Letter>(n))
  {
    LETTER_CASE(A):
      return 1;
    LETTER_CASE(B):
      // the case that is taken
      return 2;
  }
  return 0;
}
