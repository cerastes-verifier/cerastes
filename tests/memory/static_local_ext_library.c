// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, "vlibc's apart": `malloc` and `free` take no `static` local
#include <cerastes.h>
#include <stdlib.h>

int g(int x)
{
  static int n = 0;
  n = x;
  int* p = (int*)malloc(sizeof(int));
  free(p);
  CERASTES_CHECK(n == x);
  return n;
}
