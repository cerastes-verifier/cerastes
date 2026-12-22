// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (5) a `#` after the end of a comment that itself begins a line is a directive for all three
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and the orchestrator's v1.c, before the build with the rule exists: verifies.
#include <cerastes.h>

/* a comment that begins a line
   and ends before a directive */ #define SEEN 1
#if 0
/*
*/ #else
#define OTHER 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
