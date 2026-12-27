// expect: error check @ L14
// expect: error check @ L20
// expect: error postcondition @ L27
// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/sizeof_string.c
// Pins: the size without the terminator, of adjacent literals and of an embedded zero and the contract's result claimed wrong
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <stddef.h>

static int one(void)
{
  CERASTES_CHECK(sizeof("abc") == 3);  // <- here
  return 0;
}

static int two(void)
{
  CERASTES_CHECK(sizeof("a" "bc") == 5);  // <- here
  return 0;
}

int size_abc(void)
    CERASTES_ENSURES(r, r == 3)
{
  return (int)sizeof("abc");  // <- here
}

int main(void)
{
  CERASTES_CHECK(sizeof("a\0b") == 2);  // <- here
  return one() + two();
}
