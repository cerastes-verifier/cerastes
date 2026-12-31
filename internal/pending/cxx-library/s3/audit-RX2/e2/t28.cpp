#include <memory>
#include <string>
#include <vector>
#include <cerastes.h>
using V = std::vector<std::shared_ptr<const std::string>>; using W = std::shared_ptr<int[]>; using X = std::unique_ptr<char[]>; using Y = std::allocator_traits<std::allocator<int>>::pointer;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
