#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct mm { enum color m[2][2]; };
int main(void)
{
  struct mm o = {{{GREEN, RED}, {RED, GREEN}}};
  return o.m[1][1] == GREEN;
}
