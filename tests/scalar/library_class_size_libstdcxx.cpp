// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (question 1615): the size and alignment of a class of libstdc++ are the library's, 32 and 8 for `std::string`: by name, through a reference and an alias, in a bound, as a `case` label, an enumerator's value, in a `constexpr` initializer and in a contract. The twins claim the other library's numbers.
#include <cerastes.h>
#include <filesystem>
#include <locale>
#include <string>
#include <vector>

int returned()
    CERASTES_ENSURES(r, r == 32)
{
  return (int)sizeof(std::string);
}

int alignment()
    CERASTES_ENSURES(r, r == 8)
{
  return static_cast<int>(alignof(std::string));
}

int through_a_reference()
    CERASTES_ENSURES(r, r == 32)
{
  return (int)sizeof(std::string&);
}

using Text = std::string;

int through_an_alias()
    CERASTES_ENSURES(r, r == 32)
{
  return static_cast<int>(sizeof(Text));
}

int of_an_iterator()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::vector<int>::iterator);
}

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(std::string)] = {};
  a[31] = 7;
  return a[31];
}

int as_a_case_label(int n)
    CERASTES_ENSURES(r, r == (n == 32 ? 1 : 0))
{
  switch (n) {
  case sizeof(std::string):
    return 1;
  default:
    return 0;
  }
}

enum Sizes { text_size = sizeof(std::string) };

int as_an_enumerator()
    CERASTES_ENSURES(r, r == 32)
{
  return text_size;
}

int in_a_constexpr_initializer()
    CERASTES_ENSURES(r, r == 32)
{
  constexpr int k = sizeof(std::string);
  return k;
}

int in_a_contract()
    CERASTES_ENSURES(r, r == static_cast<int>(sizeof(std::string)))
{
  return 32;
}

int an_enumeration_of_the_library()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::filesystem::perm_options);
}

// `std::messages_base::catalog` is `int` in libstdc++
int a_member_type_of_the_library()
    CERASTES_ENSURES(r, r == 2147483647)
{
  std::messages_base::catalog c = 2147483647;
  return c;
}
