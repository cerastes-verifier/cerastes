#include <strings.h>
#include <cerastes.h>
int pick(const char* q)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int pick(char* q)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  decltype(index((const char*)nullptr, 97)) q = nullptr;
  return pick(q);
}
int main() { return f(); }
