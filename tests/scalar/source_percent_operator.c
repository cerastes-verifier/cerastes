// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_assertion_percent_* tests (a rejected twin does not count for the twin rule)
// Pins: (6) a `%` with an operand stays accepted: the remainder operator in code, in a contract, in a macro and on a `#if` line, `%=`, an operand on the next line, and the digraphs `<%` and `%>`, each as the last token of a `#define` (`<%` is the one `%` that may end a macro's list)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6), before any run of this file with the rule: verifies.
// Changed once, expectation unchanged: the digraphs were the braces of `f` itself, where `scripts/mutate.py --validate` finds no function body; each is now in a macro.
#include <cerastes.h>

#define REST(a, b) ((a) % (b))
#define BEGIN <%
#define END %>
#if 8 % 3 == 2
#define SEEN 1
#endif

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x % 7 % 5 + 1)
{
  BEGIN
  int y = REST(x, 7);
  y %= 5;
  int z = 9 %
          4;
  return y + z % 2 + SEEN - 1;
  END
}
