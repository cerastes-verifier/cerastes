// expect: verified
// expect: native-ok
// mode: c++20
// Pins: a function with a string literal as a default argument whose calls all write their own literal (the default's literal is never evaluated) and an int default that a call does use: only a call that EVALUATES a literal default is refused (record 0075 item 10 (g)); a written literal stays accepted beside a declaration with a literal default, and a non-literal default is no literal
// Pre-registered from record 0075 item 10 (g), the default beside a written literal (Part C1), before any run: verifies in C++ (UNCERTAIN until run on frozen/c1b: the refusal keys on the front end's generated_default_arg flag of a call's operand; the declaration alone must not be refused)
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

size_t dlen(const char *s = "dflt", int k = 3)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  (void)k;
  return my_strlen(s);
}

size_t both(void)
    CERASTES_ENSURES(r, r == 3 + 5)
{
  return dlen("abc") + dlen("hello", 7);
}
