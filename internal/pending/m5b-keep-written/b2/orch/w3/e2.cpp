#include <cerastes.h>
#include <type_traits>
#include <functional>
#include <utility>
__attribute__((noreturn)) void ex(int);
void ey(int);
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(unsigned long) CERASTES_ENSURES(r, r == 1) { return 1; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
typedef decltype(std::disjunction<std::is_same<decltype(&ex), decltype(&ey)>, std::alignment_of<char>>::value + 0) T;
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  T t = 0;
  return a[pk(t)];
}
int main() { return f() == 5 ? 0 : 1; }
