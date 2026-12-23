#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
struct tab { unop t[2]; };
int main(void)
{
  struct tab a[2] = {{{inc, NULL}}, {{NULL, NULL}}};
  struct tab b = a[0];
  return b.t[0](1);
}
