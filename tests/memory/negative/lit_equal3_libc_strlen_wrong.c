// expect: error postcondition @ L16
// mode: c23
// c-only: C++ folds strlen("literal") (refused, go-c1.md D5, M8)
// twin: tests/memory/lit_equal3_libc_strlen.c
// Pins: the same function with the sum claimed to be 5 (it is 6)
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: postcondition at the marked line
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
size_t f(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = strlen("ab");
  size_t b = strlen("ab");
  size_t c = strlen("ab");
  return a + b + c;  // <- here
}
