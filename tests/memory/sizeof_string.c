// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 8: `sizeof` of a string literal is its size with the terminator: empty, adjacent literals, an embedded zero, a macro, an array bound, a contract
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <stddef.h>

#define NAME "hello"

static char buf[sizeof NAME];
static int two[sizeof("a")];

int size_abc(void)
    CERASTES_ENSURES(r, r == (int)sizeof("abc"))
{
  return (int)sizeof("abc");
}

int main(void)
{
  int a = size_abc();
  CERASTES_CHECK(a == 4 && sizeof("") == 1 && sizeof("a" "bc") == 4);
  CERASTES_CHECK(sizeof("a\0b") == 4 && sizeof NAME == 6 && sizeof(("abc")) == 4);
  int n = (int)sizeof(NAME);
  CERASTES_CHECK(n == 6);
  CERASTES_CHECK(sizeof buf == 6 && sizeof two == 2 * sizeof(int));
  buf[sizeof NAME - 1] = 0;
  two[1] = buf[5];
  return two[1] + (a - 4) + (n - 6);
}
