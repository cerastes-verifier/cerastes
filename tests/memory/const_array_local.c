// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a local const array of integers and characters with an initializer is an ordinary local array: a variable-index read in a loop, sizeof, a const char string, a const unsigned char with a zero rest; its folded reads (C) and memory reads (C++)
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  const int a[3] = {1, 2, 3};
  const char s[] = "abc";
  const unsigned char t[4] = {1, 2};
  int sum = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= sum && sum <= 3 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    sum += a[i];
    i += 1;
  }
  int c = s[1];
  int u = t[3];
  CERASTES_CHECK(sum <= 9 && a[1] == 2);
  CERASTES_CHECK(c == 98 && s[3] == 0 && u == 0 && t[1] == 2);
  CERASTES_CHECK(sizeof a == 3 * sizeof(int) && sizeof t == 4);
  return sum - sum + c - c + u;
}
