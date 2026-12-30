// Re-read RS, finding 2.  `cerastes verify` (libstdc++ 16, the default) verifies this; g++-16, g++-15 and clang++-21 all give 16.
// std::formatter<int> holds __format::_Spec<char>, which ends in bit-fields; as a [[no_unique_address]] member the front end makes it larger.
#include <cerastes.h>
#include <algorithm>
#include <format>

using Result = std::ranges::in_out_result<char, std::formatter<int>>;

int size_of_it()
    CERASTES_ENSURES(r, r == 20)
{
  return (int)sizeof(Result);
}

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(Result)] = {};
  a[20 - 1] = 7;
  return a[20 - 1];
}

int main()
{
  return size_of_it() == 20 ? 0 : 1;
}
