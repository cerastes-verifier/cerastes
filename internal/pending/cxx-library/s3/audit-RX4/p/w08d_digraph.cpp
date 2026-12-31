#include <array>
#include <vector>
#include <atomic>
#include <charconv>
#include <cerastes.h>
struct circle { int r; };
namespace p <% enum class Shape <% circle = 5, n = sizeof(std::array<char, int(circle)>) %>; %>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 5) { return (int)p::Shape::n; }
