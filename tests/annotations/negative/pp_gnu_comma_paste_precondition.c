// expect: error precondition @ L21
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_gnu_comma_paste.c
// Pins: 0074 item 18 (Audit G5 note 6): the twin of pp_gnu_comma_paste.c: `ADD(1, 200)` passes an argument above the callee's `requires` (b <= 100) through `, ## __VA_ARGS__`: the precondition fails at the call's line (the `ensures` r == 201 holds)
// Pre-registered from Audit G5 (auditor-report-8.md, note 6), before any run: one error, `precondition` at the marked line, in both modes
#include <cerastes.h>

static int add2(int a, int b)
    CERASTES_REQUIRES(a >= 0 && a <= 100 && b >= 0 && b <= 100)
    CERASTES_ENSURES(r, r == a + b)
{
  return a + b;
}

#define ADD(a, ...) add2(a, ## __VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 201)
{
  return ADD(1, 200);  // <- here
}
