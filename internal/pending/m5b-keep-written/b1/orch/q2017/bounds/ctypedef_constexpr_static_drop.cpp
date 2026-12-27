#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
using Arr = const int[2];
int f()
{
  static constexpr Arr X = {2, 3 + (int)std::string_view("abc").find('c') * 0};
  int a[(int)X[1] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
