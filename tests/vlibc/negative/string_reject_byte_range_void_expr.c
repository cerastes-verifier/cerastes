// expect: rejected cerastes-byte_range @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_sites.c
// Pins: 0075 item 12 (home M8): a `void *` expression with no known pointee (here a conditional of two `(void *)` casts, the destination of `memcpy`): `byte_range` at the call, the only diagnostic
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe `memcpy(0, s, n)`: the same refusal text]
// Expectation corrected after its first run (question 160, Audit V1's D3): the first form `memcpy(0, s, 4)` drew glibc's `__nonnull ((1, 2))` warning (EDG #1622-D, `null_argument_for_nonnull_parameter` at the call) beside the pinned error, and macOS marks these parameters nonnull too; a null constant is no platform-neutral argument, so the argument is now `c ? (void *)t : (void *)s`, which no header warns about; the cause pinned is unchanged and the `expect:` line's only change is its line number (L13 to L15)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(int c)
{
  char s[4] = "abc";
  char t[4] = "xyz";
  memcpy(c ? (void *)t : (void *)s, s, 4);  // <- here
}
