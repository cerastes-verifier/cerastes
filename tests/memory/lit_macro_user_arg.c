// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal that a macro of the program's own file produces, as a string argument (strlen(MSG)): its whole spelling is quoted text in a verified file and decodes to the bytes the front end holds, so it is a written literal (the rule replaces the macro refusal of lit_reject_macro_user_arg.c, which retired with the decision); two uses of one macro are two occurrences
// Pre-registered from record 0075 items 8 and 10 (question 637; go-c1.md D2) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

#define MSG "hello"
size_t msg_length(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

size_t twice(void)
    CERASTES_ENSURES(r, r == 10)
{
  return my_strlen(MSG) + my_strlen(MSG);
}
