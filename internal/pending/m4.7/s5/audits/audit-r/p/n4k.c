#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct tab { unop t[2]; };
int main(void)
{
  struct tab *p = (struct tab[2]){{{inc, NULL}}, {{NULL, NULL}}};
  return p[0].t[0](1);
}
