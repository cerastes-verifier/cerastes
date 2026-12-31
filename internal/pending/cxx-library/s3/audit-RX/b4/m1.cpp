#include <utility>
#include <type_traits>
#include <algorithm>
#include <string>
#include <memory>
#include <cerastes.h>
typedef std::ranges::in_found_result<std::ranges::in_found_result<int*>> X;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace app { struct not_eof { int x; }; struct max_size { int x; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, std::conditional_t<bool(std::char_traits<char>::not_eof(std::allocator_traits<std::allocator<X>>::max_size(std::allocator<X>()))), int, char>>); }
