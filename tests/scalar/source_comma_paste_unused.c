// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_comma_paste_* tests (a rejected twin does not count for the twin rule)
// Pins: (a) a definition with the GNU comma form and no use of it is accepted, in live text and in a skipped group: the rule is about each use
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a), before any run of this file with the rule: verifies.
#include <cerastes.h>

#define LOG(f, ...) g(f, ## __VA_ARGS__)
#define NAMED(f, rest...) g(f, ## rest)
#if 0
#define SKIPPED(f, ...) g(f, ##__VA_ARGS__)
SKIPPED(0, )
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
