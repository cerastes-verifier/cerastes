#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
enum { E1 = 1 };
static unop const t[2] = {inc, NULL};
int main(void)
{
  unop a = t[true];
  unop b = t[E1];
  unop c = t[1U];
  unop d = t[1LL];
  unop e = t['\1'];
  CERASTES_CHECK(a != NULL || b != NULL || c != NULL || d != NULL || e != NULL); // wrong: all null
  return 0;
}
