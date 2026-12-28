#include "nx.h"
extern "C" unsigned long strlen(const char*);
typedef int (*reader)(const char*) noexcept(noexcept(strlen("")));
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  reader q = nullptr;
  return a[pick(q) - 1];
}
int main() { return f() == 5 ? 0 : 1; }
