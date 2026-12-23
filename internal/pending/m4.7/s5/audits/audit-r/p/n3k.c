#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct ent { int k; unop cb; };
struct reg { struct ent e[2]; };
int main(void)
{
  struct reg r = {{{1, inc}, {2, NULL}}};
  return r.e[0].cb(1);
}
