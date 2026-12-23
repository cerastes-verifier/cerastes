#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct ent { int k; enum color cb; };
struct outer { struct ent e; };
int main(void)
{
  struct outer a[2] = {{{1, GREEN}}, {{2, RED}}};
  return a[0].e.cb == GREEN;
}
