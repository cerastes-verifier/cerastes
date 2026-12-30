#include <cerastes.h>
#include <stddef.h>
struct S { int a[3]; int n; };
int f(void)
{
  struct S s = {{1, 2, 3}, 5};
  int (*pa)[3] = &s.a;
  (*(pa + 1))[0] = 7;
  CERASTES_CHECK(s.a[1] == 2);
  return s.n * 0;
}
int main(void) { return f(); }
