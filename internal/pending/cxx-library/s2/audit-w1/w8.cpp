#include <string>
#include <cerastes.h>
int pick(const wchar_t* q)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int pick(wchar_t* q)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  decltype(std::wmemchr((const wchar_t*)nullptr, L'a', 1)) q = nullptr;
  return pick(q);
}
int main() { return f(); }
