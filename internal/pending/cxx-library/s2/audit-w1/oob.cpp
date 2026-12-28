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
  char a[1] = {5};
  decltype(std::wcschr((const wchar_t*)nullptr, L'a')) q = nullptr;
  return a[pick(q) - 1] == 5 ? 1 : 0;
}
int main() { return f(); }
