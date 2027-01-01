// H28: code that branches on the comparison: the branch the compilers take is proved unreachable
#include <cerastes.h>
int main(void)
{
  const char *a = "abc";
  const char *b = "abc";
  int *p = 0;
  if (a == b) {
    return *p;
  }
  return 0;
}
