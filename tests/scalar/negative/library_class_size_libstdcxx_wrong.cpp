// expect: error postcondition @ L26
// expect: error postcondition @ L32
// expect: error postcondition @ L38
// expect: error postcondition @ L46
// expect: error postcondition @ L52
// expect: error postcondition @ L59
// expect: error postcondition @ L70
// expect: error postcondition @ L79
// expect: error postcondition @ L86
// expect: error postcondition @ L92
// expect: error postcondition @ L98
// expect: error conversion @ L105
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (question 1615, and 1617): under libstdc++ the sizes are not the other library's: 32 for `std::string`, not 24; each function claims the other library's number.
#include <cerastes.h>
#include <filesystem>
#include <locale>
#include <string>
#include <vector>

int returned()
    CERASTES_ENSURES(r, r == 24)
{
  return (int)sizeof(std::string);  // <- here
}

int alignment()
    CERASTES_ENSURES(r, r == 4)
{
  return static_cast<int>(alignof(std::string));  // <- here
}

int through_a_reference()
    CERASTES_ENSURES(r, r == 24)
{
  return (int)sizeof(std::string&);  // <- here
}

using Text = std::string;

int through_an_alias()
    CERASTES_ENSURES(r, r == 24)
{
  return static_cast<int>(sizeof(Text));  // <- here
}

int of_an_iterator()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::vector<int>::iterator);  // <- here
}

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 24)
{
  char a[sizeof(std::string)] = {};
  return (int)sizeof(a) + a[0];  // <- here
}

int as_a_case_label(int n)
    CERASTES_REQUIRES(n == 24)
    CERASTES_ENSURES(r, r == 1)
{
  switch (n) {
  case sizeof(std::string):
    return 1;
  default:
    return 0;  // <- here
  }
}

enum Sizes { text_size = sizeof(std::string) };

int as_an_enumerator()
    CERASTES_ENSURES(r, r == 24)
{
  return text_size;  // <- here
}

int in_a_constexpr_initializer()
    CERASTES_ENSURES(r, r == 24)
{
  constexpr int k = sizeof(std::string);
  return k;  // <- here
}

int in_a_contract()
    CERASTES_ENSURES(r, r == static_cast<int>(sizeof(std::string)))
{
  return 24;  // <- here
}

int an_enumeration_of_the_library()
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(std::filesystem::perm_options);  // <- here
}

// the program of question 1617: `std::messages_base::catalog` is `int` in libstdc++, so that 3000000000 does not fit in it
long a_member_type_of_the_library()
    CERASTES_ENSURES(r, r == 3000000000)
{
  std::messages_base::catalog c = 3000000000;  // <- here
  return c;
}
