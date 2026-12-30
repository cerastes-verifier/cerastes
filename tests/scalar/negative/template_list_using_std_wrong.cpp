// expect: error postcondition @ L21
// expect: error postcondition @ L27
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_using_std.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i): the comparison behind `using namespace std;` is read as a comparison, and the unqualified list with its value.
#include <algorithm>
#include <cerastes.h>
#include <type_traits>
#include <vector>

using namespace std;

int compared(int count, int n)
    CERASTES_ENSURES(r, r == (count < n ? 1 : 0))
{
  if (count < n && n > 0)
  {
    return 1;
  }
  return 0;  // <- here
}

int of_a_member_type_in_a_list()
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(remove_const_t<vector<int>::value_type>);  // <- here
}
