// Re-read RS, finding 1, a second node class: g++-16 and g++-15 give 40, clang++-21 gives 48.
#include <cerastes.h>
#include <algorithm>
#include <set>

using Node = std::_Rb_tree_node<std::ranges::in_found_result<std::ranges::in_found_result<int>>>;

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(Node)] = {};
  a[47] = 7;
  return a[47];
}

int main()
{
  return write_behind() == 7 && sizeof(Node) == 48 ? 0 : 1;
}
