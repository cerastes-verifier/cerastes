#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int use([[cerastes::owning(2)]] unop *t) { free(t); return 0; }
int main(void)
{
  return 0;
}
