#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
struct h { unop *pp; };
static unop **launder(const struct h *ph)
{
  return &ph->pp; // `unop *const *` as `unop **`
}
int main(void)
{
  const struct h ch = {&c1};
  unop **w = launder(&ch);
  return w != NULL;
}
