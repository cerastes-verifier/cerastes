#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct circle { int r; };
enum class Shape { square = 3, circle = 5 };
extern Shape e;
namespace q { using decltype(Shape { Shape(e = Shape::square) })::circle;
typedef std::array<char, int(circle)> V;
}
typedef q::V V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(V); }
