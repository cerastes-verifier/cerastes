// LW2 audit: one structure type with an array member, a zero-filled static global of it, no other structure type (no table collision)
#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

static struct P gp;

int main(void)
{
  CERASTES_CHECK(gp.a[2] == 0);
  return gp.a[2];
}
