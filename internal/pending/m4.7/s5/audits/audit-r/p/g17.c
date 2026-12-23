#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
struct tab go;
void run(void) CERASTES_REQUIRES(cerastes_reads(go.f)) CERASTES_ENSURES(cerastes_reads(go.f));
static int f(int x) CERASTES_REQUIRES(cerastes_reads(go.f)) CERASTES_ENSURES(cerastes_reads(go.f))
{
  run();
  return x;
}
int main(void) { go.f[0] = f; return f(1); }
