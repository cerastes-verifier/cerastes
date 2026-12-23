#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
struct box { struct tab *inner; };
void fire(const struct box *b) CERASTES_REQUIRES(cerastes_reads(*b) && b->inner != NULL && cerastes_reads(*b->inner)) CERASTES_ENSURES(cerastes_reads(*b) && cerastes_reads(*b->inner));
static int handler(int x)
{
  struct tab o = {{NULL, NULL}};
  o.f[1] = handler;
  struct box b = {&o};
  fire(&b);
  return x;
}
int main(void) { return handler(1); }
