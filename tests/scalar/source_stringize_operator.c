// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (6) a `#` that is no gcc assertion stays accepted: a function-like macro's stringize operator, `#` in a string literal of an object-like macro, `##` and a `#` in a comment on an `#if` line (the macros are not used: cerastes refuses a string literal that a macro forms)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and M4.6 session 11's il-analyst report 2, before the build with the rule exists: verifies.
#include <cerastes.h>

#define STR(x) #x
#define HASH "#"
#if 0
#define JOINED 1 ## 2
"#" '#' /* # */
#endif
#if 1 // # in a comment
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
