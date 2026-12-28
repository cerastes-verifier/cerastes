#include <cerastes.h>

struct s {
  int g[2][2];
};

static struct s S = {{{1, 2}, {3, 4}}};

int main(void)
{
  int v = S.g[1][1];
  return v - v;
}
