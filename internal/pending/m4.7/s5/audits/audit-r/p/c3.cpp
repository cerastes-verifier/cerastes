#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static constexpr unop table[3] = {inc, nullptr, dec};
int main()
{
  int a = table[1] != nullptr;
  CERASTES_CHECK(a == 1); // wrong
  return a;
}
