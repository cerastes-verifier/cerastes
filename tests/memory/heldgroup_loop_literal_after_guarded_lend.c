// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: a callee that may keep a share of a string literal (its partner in `ensures` is guarded, which counts as keeping) and gives it back here, then a loop reads the literal: the literal's three rows are asked before the loop and at the end of its body, and they hold
// Expected from record 0087 item 5, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Gives the share of the character back when `back` is not 0, and keeps it otherwise.
void lend_char(const char *x, int back)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(back == 0 || cerastes_reads(*x))
{
  (void)x;
  (void)back;
}

int main(void)
{
  const char *s = "abc";
  lend_char(s + 1, 1);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s[i] == 0) {
      break;
    }
    i++;
  }
  return 0;
}
