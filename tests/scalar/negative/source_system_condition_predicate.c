// expect: rejected cerastes-ambiguous_source_text @ L6
// mode: c23, c++20; platform: linux
// twin: tests/scalar/source_system_condition_macro.c
// Pins: a macro of the program that a system header's own condition reads must pass the rules of a condition line: here it holds the name `cpu`, which nothing else refuses in a macro that no `#if` line of the program reaches (the value is the same for the three: fail closed). The macro was `_POSIX_C_SOURCE` on the first run on c3c and the program verified in c++20, rightly: there `_GNU_SOURCE` is predefined and <features.h> replaces `_POSIX_C_SOURCE` before any condition reads it. `_FILE_OFFSET_BITS` is read by a condition in both languages
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) as amended after Audit B (H2), before any run of this file on a build with the amended rule: one error at line 6.
#define _FILE_OFFSET_BITS (64 + 0 * cpu)
#include <cerastes.h>

#include <limits.h>
#define V 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;
}
