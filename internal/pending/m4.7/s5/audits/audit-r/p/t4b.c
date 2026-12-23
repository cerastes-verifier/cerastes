#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
unop gt[2];
void run(void) CERASTES_REQUIRES(cerastes_owns(gt)) CERASTES_ENSURES(cerastes_owns(gt));
static int f(int x) CERASTES_REQUIRES(cerastes_owns(gt)) CERASTES_ENSURES(cerastes_owns(gt))
{
  run();
  return x;
}
int main(void) { gt[0] = f; return f(1); }
