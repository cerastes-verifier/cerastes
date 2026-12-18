// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: vlibc's strlen over a const char array (global and static local) and over a pointer into it: the trusted contract's string atom is supplied from the held share (half of it lent)
// Pre-registered from record 0075 items 6 (iii), 11 (c) and 14 (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const char G[] = "Hello, world!";

size_t whole(void)
    CERASTES_ENSURES(r, r == 13)
{
  return strlen(G);
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  return strlen(&G[10]);
}

size_t local(void)
    CERASTES_ENSURES(r, r == 2)
{
  static const char L[] = "ab";
  return strlen(L);
}

int main(void)
{
  size_t a = whole();
  size_t b = tail();
  size_t c = local();
  CERASTES_CHECK(a == 13 && b == 3 && c == 2);
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
