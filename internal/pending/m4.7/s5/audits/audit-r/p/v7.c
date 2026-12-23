#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop gt[2] = {inc, dec};
static int use(void) CERASTES_REQUIRES(cerastes_reads(gt)) CERASTES_ENSURES(cerastes_reads(gt))
{
  CERASTES_CHECK(gt[0] == inc); // wrong: only the type
  return 0;
}
int main(void) { return use(); }
