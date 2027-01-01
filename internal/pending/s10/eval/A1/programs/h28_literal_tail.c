// H28: a literal and the tail of another: "xabc" + 1 against "abc" (may share storage)
#include <cerastes.h>
int main(void)
{
  const char *a = "xabc";
  const char *b = "abc";
  int r = (a + 1 == b);
  CERASTES_CHECK(r == 0);
  return r;
}
