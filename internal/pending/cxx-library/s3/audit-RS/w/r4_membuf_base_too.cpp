// Re-read RS, finding 1, the form that the base verifies too: g++-16 and g++-15 give 8, clang++-21 gives 12.
// The base asked the namespace alone (`std`), and `__gnu_cxx::__aligned_membuf` is outside it.
#include <cerastes.h>
#include <algorithm>
#include <list>

using Inner = std::ranges::in_found_result<int>;
using Outer = std::ranges::in_found_result<Inner>;

int size_of_it()
    CERASTES_ENSURES(r, r == 12)
{
  return (int)sizeof(__gnu_cxx::__aligned_membuf<Outer>);
}

int main()
{
  return size_of_it() == 12 ? 0 : 1;
}
