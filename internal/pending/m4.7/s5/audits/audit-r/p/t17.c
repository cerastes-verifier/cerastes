#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x)
{
  unop t[1] = {f};
  return t[0](x);
}
int main(void) { return f(1); }
