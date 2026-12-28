#include <climits>
#include <cstddef>
#include <cstdio>
#include <cerastes.h>
struct P { int x; int y[3]; };
enum class Mode { A, B, Last };
enum Color { Red, Green = sizeof(int), Blue };
constexpr int kTab[3] = {2, 3, 4};
constexpr char kStr[] = "abcd";
const int kN = 3;
namespace ns { inline constexpr int kIn = 3; static constexpr unsigned kU = 2; }
using ns::kIn;
#define COUNT(a) (sizeof(a) / sizeof((a)[0]))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  // sizeof(static_cast<P*>(nullptr)->y) / sizeof(int)
  int b[sizeof(static_cast<P*>(nullptr)->y) / sizeof(int)] = {}; b[0] = 1;
  return n;
}
int main() { return f(1); }
