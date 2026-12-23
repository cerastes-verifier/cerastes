#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static constexpr unop table[3] = {inc, nullptr, dec};
int main()
{
  constexpr int k = 1;
  unop p = table[k];
  return p(1); // wrong: null
}
