#include <utility>
#include <type_traits>
#include <filesystem>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, char> first;
struct std::filesystem::path_mine { int a[1]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return 4; }
