#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[3] = {inc, NULL, inc};
int main(void)
{
  (void)table[3]; // past the end
  table[7];
  return 0;
}
