#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct ét { int r; };
enum class Shape { square = 3, ét = 5 };
namespace q { using Shape::ét;
typedef std::array<char, int(\u00e9t)> V; }
typedef q::V V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(V); }
