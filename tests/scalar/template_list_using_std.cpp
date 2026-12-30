// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i): behind `using namespace std;` a function template of the library is left out, so `count < n && n > 0` over an own `count` is a comparison; a class template and a listed member type written unqualified is accepted. The twin claims other values.
#include <algorithm>
#include <cerastes.h>
#include <type_traits>
#include <vector>

using namespace std;

int compared(int count, int n)
    CERASTES_ENSURES(r, r == (count < n && n > 0 ? 1 : 0))
{
  if (count < n && n > 0)
  {
    return 1;
  }
  return 0;
}

int of_a_member_type_in_a_list()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(remove_const_t<vector<int>::value_type>);
}
