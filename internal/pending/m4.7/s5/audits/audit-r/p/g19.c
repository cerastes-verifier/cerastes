#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct ent { int k; unop cb; };
struct ent ge[2];
void run(void) CERASTES_REQUIRES(cerastes_reads(ge)) CERASTES_ENSURES(cerastes_reads(ge));
static int f(int x) CERASTES_REQUIRES(cerastes_reads(ge)) CERASTES_ENSURES(cerastes_reads(ge))
{
  run();
  return x;
}
int main(void) { ge[1].cb = f; return f(1); }
