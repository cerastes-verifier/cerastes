#include <cerastes.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item s = {1, 2};
  __typeof__(s.id) x = 5;
  *(int *)&x = 6;
  CERASTES_CHECK(x == 6);
  return s.count;
}
