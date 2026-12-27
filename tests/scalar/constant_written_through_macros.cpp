// expect: verified
// expect: native-ok
// Pins: record 0020, question 1614: ordinary forms stay accepted: an empty `{}` of a braced list written over two lines, a `case` label and an empty `{}` that a macro of the file writes, and `sizeof` of a structure of the C library
#include <cerastes.h>
#include <ctime>

struct Pair
{
  int x;
  int* y;
};

int over_two_lines(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  Pair p = {
    n,
    {}};
  return p.x + (p.y == nullptr ? 0 : 1);
}

enum class Letter { A, B };
#define LETTER_CASE(x) case Letter::x

int case_from_a_macro(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (static_cast<Letter>(n))
  {
    LETTER_CASE(A):
      return 1;
    LETTER_CASE(B):
      return 2;
  }
  return 0;
}

#define EMPTY_BRACES {}

int braces_from_a_macro()
    CERASTES_ENSURES(r, r == 0)
{
  int x = EMPTY_BRACES;
  return x;
}

int of_a_library_structure()
    CERASTES_ENSURES(r, r == 56)
{
  return static_cast<int>(sizeof(std::tm));
}
