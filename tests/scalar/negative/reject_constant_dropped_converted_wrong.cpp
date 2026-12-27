// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L51
// expect: rejected cerastes-unsupported_expression @ L66
// expect: rejected cerastes-unsupported_expression @ L81
// expect: rejected cerastes-unsupported_expression @ L96
// expect: rejected cerastes-unsupported_expression @ L111
// expect: rejected cerastes-unsupported_expression @ L126
// expect: rejected cerastes-unsupported_expression @ L141
// expect: rejected cerastes-unsupported_expression @ L156
// expect: rejected cerastes-unsupported_expression @ L171
// expect: rejected cerastes-unsupported_expression @ L186
// expect: rejected cerastes-unsupported_expression @ L201
// expect: rejected cerastes-unsupported_expression @ L216
// expect: rejected cerastes-unsupported_expression @ L231
// expect: rejected cerastes-unsupported_expression @ L239
// twin: tests/scalar/constant_front_end_made_values.cpp
// Pins: record 0020, question 1614: a computed value that the front end converts to another type (a `case` label of an integer, a character, an enumeration or `bool` type, and an array element) is judged by what was written
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

enum Plain { plain_zero = 0, plain_one = 1 };
enum class Scoped { zero = 0, one = 1 };
enum Wide : long { wide_zero = 0, wide_one = 1 };

// the compilers return 1
int sub_long(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  long k = static_cast<long>(n - 1);
  switch (k)
  {
    case DIFF - 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_size(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  decltype(sizeof(0)) k = static_cast<decltype(sizeof(0))>(n - 1);
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_i128(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  __int128 k = n - 1;
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_char32(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  char32_t k = static_cast<char32_t>(n - 1);
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_uchar(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char k = static_cast<unsigned char>(n - 1);
  switch (k)
  {
    case static_cast<unsigned char>(DIFF % 2):  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int sub_ushort(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned short k = static_cast<unsigned short>(n - 1);
  switch (k)
  {
    case static_cast<unsigned short>(DIFF - 2):  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_int_from_uchar(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int k = n - 1;
  switch (k)
  {
    case static_cast<unsigned char>(DIFF % 2):  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_plain_enum(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  Plain k = static_cast<Plain>(n - 1);
  switch (k)
  {
    case static_cast<Plain>(DIFF % 2):  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int sub_scoped_enum(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  Scoped k = static_cast<Scoped>(n - 1);
  switch (k)
  {
    case static_cast<Scoped>(DIFF - 2):  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_wide_enum(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  Wide k = static_cast<Wide>(n - 1);
  switch (k)
  {
    case Wide{DIFF % 2}:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int mod_bool(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  bool k = n != 1;
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// a `true` of the front end: the compilers' label is 0 and they return 0
int eq_long(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  long k = static_cast<long>(n - 1);
  switch (k)
  {
    case DIFF == 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// a `true` of the front end: the compilers' label is 0 and they return 0
int eq_scoped_enum(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  Scoped k = static_cast<Scoped>(n - 1);
  switch (k)
  {
    case static_cast<Scoped>(DIFF == 2):  // <- here
      return 0;
    default:
      return 1;
  }
}

// `!` of a computed 0: the compilers' label is 0 and they return 0
int not_long(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  long k = static_cast<long>(n - 1);
  switch (k)
  {
    case static_cast<long>(!(DIFF % 2)):  // <- here
      return 0;
    default:
      return 1;
  }
}

// no `switch`: an element of another type than its value; the compilers return 1
[[maybe_unused]] constexpr long converted_element[1] = {DIFF % 2};  // <- here
long element_of_a_long_array()
    CERASTES_ENSURES(r, r == 0)
{
  return converted_element[0];
}
