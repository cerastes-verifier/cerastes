// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `const char *p = &"abc"[4];`: a pointer formed exactly one past the end of a literal (4 cells with the terminator), compared with null and never read: the bound row of the pointer addition allows one past the end, so the program verifies. It kills the weakened bound row (`len < offset + 4 + 1`, viper_mutate's bound-widened) that no must-fail lit_offset_past_end_* pin can (they are two past the end; test-mutator-s6 report 1, step 4)
// Pre-registered from record 0075 items 8 and 10 (the session 6 follow-up to step 4 of test-mutator-s6), before any run: verified in both modes (probed on frozen/c2: exit 0 in both modes)
#include <cerastes.h>
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = &"abc"[4];
  return p == 0;
}
