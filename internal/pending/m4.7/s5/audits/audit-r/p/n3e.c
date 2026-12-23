#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct ent { int k; enum color cb; };
struct reg { struct ent e[2]; };
int main(void)
{
  struct reg r = {{{1, GREEN}, {2, RED}}};
  return r.e[0].cb == GREEN;
}
