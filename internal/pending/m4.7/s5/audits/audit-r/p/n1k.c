#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
enum color { RED, GREEN };
struct mm { unop m[2][2]; };
int main(void)
{
  struct mm o = {{{inc, NULL}, {NULL, inc}}};
  return o.m[1][1](1);
}
