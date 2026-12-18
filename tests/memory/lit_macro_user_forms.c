// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: more spellings of a program's own macro: a macro of two adjacent literals, a macro defined through another macro of the file (the final token is quoted text of the file), a function-like macro whose argument is a written literal (the literal is written at the use). UNCERTAIN: the written-literal test reads the original range of each form; each is expected accepted (rule (d): the whole spelling is quoted text in a verified file), one first run may refuse the nested or the function-like one
// Pre-registered from record 0075 items 8 and 10 (question 637) (Part C1), before any run: verifies in both modes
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

#define PAIR "ab" "cd"
#define INNER "xyz"
#define OUTER INNER
#define IDENT(x) x
size_t pair_length(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(PAIR);
}

size_t outer_length(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(OUTER);
}

size_t ident_length(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(IDENT("qr"));
}
