// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected config_read_* tests (a rejected twin does not count for the twin rule)
// Pins: the paste gate of the formed-name route (record 0011 item 4; questions 667 and 672, Audit A's B1): with no paste operator anywhere (no `#define` of the program holds one, no command-line macro, and the only header is <cerastes.h>, whose macros the program names hold none) nothing can be formed, so the one-letter identifiers `u`, `n`, `i`, `x`, `l` (the letters of `unix` and `linux`) and the words `f` and `add` (the letters of group H's `fadd`) do not make a listed name: verifies in both modes. The twin of tests/scalar/negative/config_read_paste_one_letter_names.c, the same locals and parameters with a pasting macro added, which is refused as the listed limit, and of the config_read_paste_unix_* pins
// Pre-registered from record 0011 item 4 (the c5 build), before any run on c5: verifies in both modes: no listed name is written, no paste is reachable.
#include <cerastes.h>

int add(int u, int n)
    CERASTES_REQUIRES(0 <= u && u < 100 && 0 <= n && n < 100)
    CERASTES_ENSURES(r, r == u + n)
{
  return u + n;
}

int f(int u, int n)
    CERASTES_REQUIRES(0 <= u && u < 100 && 0 <= n && n < 100)
    CERASTES_ENSURES(r, r == u + n + 10)
{
  int i = u;
  int x = n;
  int l = 10;
  return add(i, x) + l;
}
