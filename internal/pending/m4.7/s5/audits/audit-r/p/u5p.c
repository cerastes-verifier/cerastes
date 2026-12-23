#include <cerastes.h>
#include <stddef.h>
static int gx;
struct tab { int *t[2]; };
int main(void)
{
  struct tab a[2] = {{{&gx, NULL}}, {{NULL, NULL}}};
  struct tab b = a[0];
  return b.t[1] == NULL;
}
