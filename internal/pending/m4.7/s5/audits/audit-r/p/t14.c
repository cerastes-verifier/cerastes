#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
void fire(unop **pp) CERASTES_REQUIRES(cerastes_reads_range(pp, 1) && pp[0] != NULL && cerastes_reads(*pp[0])) CERASTES_ENSURES(true);
static int handler(int x)
{
  unop cell = handler;
  unop *arr[1] = {&cell};
  fire(arr);
  return x;
}
int main(void) { return handler(1); }
