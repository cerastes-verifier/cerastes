// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `strncpy` in vlibc's <string.h>: with `n` above `strlen(src)` the copy is a string of the same length (the clause `__n <= strlen(src) || dest[strlen(src)] == 0`, as `strcpy`'s ground row, question 616), its bytes are the source's and the rest of the `n` are zero
// Pre-registered before any run of this file: verifies in both modes (`strlen` of the copy verified in 18 s against the same contract on a user declaration, and failed without the clause)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

size_t copy(void)
    CERASTES_ENSURES(r, r == 3)
{
  char d[8];
  strncpy(d, "abc", 8);
  CERASTES_CHECK(d[0] == 'a');
  CERASTES_CHECK(d[7] == 0);
  return strlen(d);
}
