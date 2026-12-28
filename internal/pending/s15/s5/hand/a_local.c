#include <cerastes.h>

struct item {
  int id;
  int count;
};

int main(void)
{
  struct item s = {1, 2};
  s.count = 3;
  CERASTES_CHECK(s.id == 1 && s.count == 3);
  return 0;
}
