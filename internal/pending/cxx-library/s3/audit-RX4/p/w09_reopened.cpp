#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct circle { int r; };
enum class Shape : int;
enum class Shape : int { square = 3, circle = 5 };
namespace q { using ::Shape::circle;
typedef std::array<char, int(circle)> V;
}
typedef q::V V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(V); }
