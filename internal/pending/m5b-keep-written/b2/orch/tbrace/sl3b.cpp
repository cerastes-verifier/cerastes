#include <source_location>
#include <type_traits>
#include <string_view>
#include <cerastes.h>
int pick(int q)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pick(long q)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  decltype(std::conditional_t<(std::string_view(std::source_location::current().function_name()) == "int f()"), int, long>{}) q = 0;
  return pick(q);
}
int main() { return f(); }
