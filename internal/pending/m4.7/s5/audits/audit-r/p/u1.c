#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x);
struct ent { int k; unop cb; };
static struct ent ents[2] = {{1, f}, {2, NULL}};
static int f(int x) CERASTES_REQUIRES(cerastes_reads(ents)) CERASTES_ENSURES(cerastes_reads(ents))
{
  if (ents[0].cb != NULL) { return ents[0].cb(x); }
  return x;
}
int main(void) { return f(1); }
