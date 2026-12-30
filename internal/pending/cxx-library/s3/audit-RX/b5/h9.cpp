#include <utility>
#include <type_traits>
#include <bits/allocator.h>
#include <bits/alloc_traits.h>
#include <cerastes.h>
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; namespace app { struct max_size { int x; }; struct not_eof { int x; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, std::conditional_t<bool(std::allocator_traits<std::allocator<int>>::max_size(std::allocator<int>())), int, char>>); }
