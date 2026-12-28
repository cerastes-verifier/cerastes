#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
constexpr int X[2][2] = {{1, 2}, {std::string_view("c").compare("a"), 4}};
int f()
{
  int a[(int)X[1][0] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
