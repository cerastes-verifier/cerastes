// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: const char arrays from string initializers (Part A's item 2 rule): an exact-size one with its terminator, a longer one with a zero rest, an unsigned char one; the string argument (item 6 (iii)) measures the first two through StrRoot::Array over the held share
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

static const char S[] = "hello";
static const char T[8] = "abc";
static const unsigned char U[4] = "ab";

size_t s_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

size_t t_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(T);
}

int main(void)
{
  size_t a = s_len();
  size_t b = t_len();
  int u = U[1];
  CERASTES_CHECK(a == 5 && b == 3);
  CERASTES_CHECK(S[5] == 0 && T[7] == 0 && T[3] == 0);
  CERASTES_CHECK(u == 98 && U[2] == 0 && U[3] == 0);
  (void)a;
  (void)b;
  return (int)(u - u);
}
