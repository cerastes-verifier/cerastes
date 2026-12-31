// Re-read RS, finding 1.  `cerastes verify` (libstdc++ 16, the default) verifies this; g++-16 and g++-15 give 24, clang++-21 gives 32.
// std::_List_node<T> holds `__gnu_cxx::__aligned_membuf<T>`, whose only member is `unsigned char _M_storage[sizeof(T)]`: T does not
// stand in it, so (f)'s walk does not see that T = in_found_result<in_found_result<int>> is 8 bytes for g++ and 12 for clang.
#include <cerastes.h>
#include <algorithm>
#include <list>

using Inner = std::ranges::in_found_result<int>;
using Outer = std::ranges::in_found_result<Inner>;
using Node = std::_List_node<Outer>;

int size_of_it()
    CERASTES_ENSURES(r, r == 32)
{
  return (int)sizeof(Node);
}

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(Node)] = {};
  a[31] = 7;
  return a[31];
}

int main()
{
  return size_of_it() == 32 ? 0 : 1;
}
