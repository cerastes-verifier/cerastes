#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

static struct Q gq[3] = {{1, {2, 3}}, {4, {5, 6}}, {7, {8, 9}}};

int main(void)
{
  gq[0] = gq[1];
  CERASTES_CHECK(gq[0].a[1] == 6);
  return 0;
}
