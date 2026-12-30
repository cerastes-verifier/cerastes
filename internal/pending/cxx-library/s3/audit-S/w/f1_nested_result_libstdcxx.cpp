// Audit S, finding 1.  `cerastes verify` (libstdc++ 16, the default) verifies this; g++-16 and g++-15 give 16, clang++-21 gives 24.
// std::ranges::in_found_result<I> is { [[no_unique_address]] I in; bool found; } (what std::ranges::next_permutation returns):
// g++ reuses the tail padding of a class that has a [[no_unique_address]] member, clang does not when the class is otherwise a POD.
#include <cerastes.h>
#include <algorithm>

using Inner = std::ranges::in_found_result<int*>;
using Outer = std::ranges::in_found_result<Inner>;

int size_of_it()
    CERASTES_ENSURES(r, r == 24)
{
  return (int)sizeof(Outer);
}

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(Outer)] = {};
  a[23] = 7;
  return a[23];
}

int main()
{
  return size_of_it() == 24 ? 0 : 1;
}
