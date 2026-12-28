// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `static const bool is_vowel[26]` read at a symbolic index, and a `const` array of structures with field designators and the zero fill
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const bool is_vowel[26] = {true, false, false, false, true, false, false, false, true, false, false, false, false,
                                  false, true, false, false, false, false, false, true, false, false, false, false, false};
static const struct P T[3] = {{.x = 1, .y = 2}, {.x = 0, .y = 0}, {.x = 0, .y = 9}};

int vowel(int c)
    CERASTES_REQUIRES(0 <= c && c < 26)
    CERASTES_ENSURES(r, r == (c == 0 || c == 4 || c == 8 || c == 14 || c == 20 ? 1 : 0))
{
  return is_vowel[c] ? 1 : 0;
}

int main(void)
{
  int a = vowel(4) + vowel(5) + vowel(20);
  CERASTES_CHECK(a == 2 && is_vowel[0] && !is_vowel[25]);
  CERASTES_CHECK(T[0].x == 1 && T[0].y == 2 && T[1].x == 0 && T[1].y == 0 && T[2].x == 0 && T[2].y == 9);
  return (a - 2) + (T[0].x - 1) + (T[2].y - 9);
}
