#include <string_view>
#include <cerastes.h>
int* f()
    CERASTES_ENSURES(r, r == nullptr)
{
  return (int*)(long)!noexcept(std::string_view("a").find('a'));
}
