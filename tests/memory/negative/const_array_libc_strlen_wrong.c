// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_libc_strlen.c
// Pins: strlen of the tail from offset 10 of "Hello, world!" is 3: claimed 4 fails the postcondition
// Pre-registered from record 0075 items 6 (iii), 11 (c) and 14 (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const char G[] = "Hello, world!";

size_t tail(void)
    CERASTES_ENSURES(r, r == 4)
{
  return strlen(&G[10]);  // <- here
}

int main(void)
{
  size_t b = tail();
  (void)b;
  return 0;
}
