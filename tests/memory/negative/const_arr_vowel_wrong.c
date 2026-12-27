// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/const_arr_vowel.c
// Pins: the vowel table's contract without `u`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const bool is_vowel[26] = {true, false, false, false, true, false, false, false, true, false, false, false, false,
                                  false, true, false, false, false, false, false, true, false, false, false, false, false};

int vowel(int c)
    CERASTES_REQUIRES(0 <= c && c < 26)
    CERASTES_ENSURES(r, r == (c == 0 || c == 4 || c == 8 || c == 14 ? 1 : 0))
{
  return is_vowel[c] ? 1 : 0;  // <- here
}

int main(void)
{
  return 0;
}
