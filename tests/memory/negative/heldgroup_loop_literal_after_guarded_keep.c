// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_after_guarded_lend.c
// Pins: 0087 item 5: the callee keeps the share of the string literal (the guard of its partner is false), then a loop reads the literal: `permission` at the loop (record 0087 item 5, questions 1925 (a) and 2207; before: an internal error)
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
  lend_char(s + 1, 0);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {  // <- here
    if (s[i] == 0) {
      break;
    }
    i++;
  }
  return 0;
}
