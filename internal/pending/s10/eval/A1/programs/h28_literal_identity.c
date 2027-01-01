// H28: two string literals of one spelling: C leaves unspecified whether they are one object (C23 6.4.5p7); gcc and clang merge them
#include <cerastes.h>
int main(void)
{
  const char *a = "abc";
  const char *b = "abc";
  int r = (a == b);
  CERASTES_CHECK(r == 0);
  return r;
}
