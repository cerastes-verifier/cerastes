// expect: rejected cerastes-verifier_header_name @ L10
// mode: c++20
// twin: tests/vlibc/header_name_included_after_shim.c
// Pins: record 0083 item 10: a read in an unevaluated operand is a read: `decltype(&vlibc_abs)` names a function that only cerastes sees behind a bare `<stdlib.h>` (the advisor's answer to question 1; its program has the operand in a template, which `cerastes verify` refuses for itself first).
// Pre-registered from record 0083 item 10 and its line in "Tests" before the run.
#include <stdlib.h>

int arm(void)
{
  using F = decltype(&vlibc_abs);  // <- here
  return 0;
}
