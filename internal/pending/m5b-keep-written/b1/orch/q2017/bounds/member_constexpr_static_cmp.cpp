#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
int f()
{
  static constexpr P X[2] = {{1}, {std::string_view("c").compare("a")}};
  int a[(int)X[1].x + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
