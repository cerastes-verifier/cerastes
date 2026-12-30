#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct circle { int r; };
enum class Shape { circle = 5 };
typedef std::vector<circle> VV;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(VV*); }
