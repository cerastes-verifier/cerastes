#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
int f()
{
  static constexpr bool X[2] = {(1 + (int)std::string_view("abc").find('c') * 0) == 1, false};
  int a[(int)X[0] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
