#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static unop gt[2];
static int f(int x) CERASTES_REQUIRES(cerastes_reads(gt))
{
  if (gt[0] != NULL) { return gt[0](x); }
  return x;
}
int main(void) { gt[0] = f; return f(1); }
