// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/scalar/call_void_macro.c
// Pins: M4.5f5 session 3's item 1 (home M8: a void call through a macro beside a cast, a comma, a conditional or in a for step has no consumer; the re-read I1, build/m4.5f5/s3/auditor-report-1.md, issue 2): the peel takes a macro's void call only as the WHOLE expression statement, so `for (...; ...; NOP(i))` (a macro call as a for step) is NOT peeled and is refused as before item 1, with two kinds of error: `the value of a void call is used` at the `#define` line (the macro's body) and `an expression of type void that is not a call` at the use line
// Pre-registered from item 1's re-read (the auditor's probes rr-i1/a_unch.c and a_step.c and build/m4.5f5/s3/probes/macro3.c to macro5.c: these two errors at these two lines, the `#define` error printed once however many uses), before any run on the fixed binary
#include <cerastes.h>

void nop(int v)
    CERASTES_REQUIRES(v >= 0)
{
  (void)v;
}

#define NOP(x) nop(x)  // <- here

void use(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  for (i = 0; i < 3; NOP(i)) {  // <- here
    i++;
  }
}
