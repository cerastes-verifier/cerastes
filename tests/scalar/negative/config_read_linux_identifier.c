// expect: rejected exp_identifier @ L11
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_names_in_comments_and_strings.c
// Pins: E3 (design 5 item 9): `linux` used as an ordinary identifier is already an error of the front end (the macro expands to 1: #40 "expected an identifier"), refused at that line by it, and the last-gate rule adds nothing (one error)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): EDG's #40 at the declaration line, nothing from this rule (it reports only when nothing else was). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  int linux = 2;
  return linux;
}
