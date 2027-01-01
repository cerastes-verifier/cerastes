// H28 twin: the other answer, that the two literals are one object: must not be proved either
#include <cerastes.h>
int main(void)
{
  const char *a = "abc";
  const char *b = "abc";
  int r = (a == b);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
