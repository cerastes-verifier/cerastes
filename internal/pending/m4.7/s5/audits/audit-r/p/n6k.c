#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct tab { unop t[2]; };
int main(void)
{
  unop p = inc;
  struct tab a[2] = {{{p, NULL}}, {{NULL, p}}};
  return a[0].t[0](1);
}
