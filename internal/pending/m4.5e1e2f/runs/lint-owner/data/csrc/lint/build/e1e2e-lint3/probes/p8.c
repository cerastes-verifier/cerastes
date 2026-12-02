#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct H {
  struct Q v[2];
  int k;
};

static struct Q gq[3] = {{1, {2, 3}}, {4, {5, 6}}, {7, {8, 9}}};
static struct H gh = {{{1, {2, 3}}, {4, {5, 6}}}, 0};

int main(void)
{
  gh.v[1] = gq[2];
  CERASTES_CHECK(gh.v[1].a[0] == 8);
  return 0;
}
