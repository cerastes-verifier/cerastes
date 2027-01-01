// H29: the same in a check: is a check read as code (the one-past row) or as a contract (identity)?
#include <cerastes.h>
struct S { int x; int y; };
int main(void)
{
  struct S s = {1, 2};
  CERASTES_CHECK(&s.x + 1 != &s.y);
  return s.x - 1;
}
