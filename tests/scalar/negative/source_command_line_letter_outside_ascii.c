// expect: rejected cerastes-ambiguous_source_text @ none
// mode: c23, c++20
// verify-options: -DX=ê
// twin: tests/scalar/source_command_line_literal_outside_ascii.c
// Pins: (4) the front end reads the bytes of a `-D` value one by one outside its literals: `-DX=ê` named its variable `Ãª` (1) where gcc and clang name `ê` (0), so `r == 1` was proved of a program that returns 0
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4) and session 11's probe (edg-backend-679, pr2/dd.c), before the build with the rule exists: one error with no position (the macro is defined on the command line).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int Ãª = 1;
  int ê = 0;
  if (ê == 2)
  {
    return 2;
  }
  (void)Ãª;
  return X;
}
