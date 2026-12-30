#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct circle { int r; };
#include <rx4_w06_hdr_enum_using.h>
namespace q { using Shape::circle;
typedef std::array<char, int(circle)> V;
}
typedef q::V V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(V); }
