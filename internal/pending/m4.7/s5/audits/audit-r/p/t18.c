#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x)
{
  return ((unop[1]){f})[0](x);
}
int main(void) { return f(1); }
