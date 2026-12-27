// expect: rejected cerastes-unsupported_declaration @ L13
// expect: rejected cerastes-unsupported_declaration @ L14
// expect: frontend-warning declared_but_not_referenced @ L14
// c-only: a `register` asm label is C only (C++17 removed `register`); platform: macos
// twin: tests/memory/reserved_name_near.c
// Pins: 0076 item 8, question 836: the macOS half of register_asm_label.c (`ebx` is no arm64 register, so there the front end's
// `bad_reg_name` comes first): the same program in the arm64 register `x19`, and each declaration is refused. The `expect:`
// lines are pre-registered and first run in CI (question 160: they may be corrected after that first run).
#include <cerastes.h>

int main(void)
{
  register int a __asm__("x19") = 1;  // <- here
  register int b __asm__("x19") = 2;  // <- here
  CERASTES_CHECK(a == 1);
  return a == 1 ? 0 : 1;
}
