#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
unop gm[2][2];
void run(void) CERASTES_REQUIRES(cerastes_reads(gm)) CERASTES_ENSURES(cerastes_reads(gm));
static int f(int x) CERASTES_REQUIRES(cerastes_reads(gm)) CERASTES_ENSURES(cerastes_reads(gm))
{
  run();
  return x;
}
int main(void) { gm[1][0] = f; return f(1); }
