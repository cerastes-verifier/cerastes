#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
extern "C" int abs(int);
struct circle { int r; };
enum class Shape { circle = 1 + noexcept(abs(0)) };
namespace q { using decltype(Shape::circle)::circle;
typedef std::array<char, int(circle)> V;
}
typedef q::V V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(V); }
