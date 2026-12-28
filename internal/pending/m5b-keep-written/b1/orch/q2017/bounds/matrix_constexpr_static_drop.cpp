#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
int f()
{
  static constexpr int X[2][2] = {{1, 2}, {3 + (int)std::string_view("abc").find('c') * 0, 4}};
  int a[(int)X[1][0] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
