#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int zero(int x) { (void)x; return 0; }
struct reg { [[cerastes::owning]] unop *tab; int n; };
int main(void)
{
  struct reg r = {NULL, 0};
  return r.tab == NULL;
}
