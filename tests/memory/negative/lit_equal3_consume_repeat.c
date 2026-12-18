// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/lit_equal3_keep_repeat.c
// Pins: a pointer local tied to "abc" passed four times to a callee that consumes the string atom (requires without an ensures), beside g, a second holder of an equal occurrence. CORRECTED under question 160 (first run on frozen/c1b, test-mutator-c4's report 2): pre-registered as a positive (UNCERTAIN: a consumed lend may leave the caller too little); the run reports a mapped `permission` at the THIRD call ("searches `p` for the terminator of the string passed to `eat` without holding every element up to the end of its buffer: a callee may have kept them"): two consuming calls verify (lit_keeping_callee_main.c), the third does not. Fail closed and mapped (never exit 3), which is what record 0075 item 10 (i) asks of this shape; the keeping twin (lit_equal3_keep_repeat.c) verifies the same four calls
// Pre-registered from record 0075 item 10 (i) (Audit C1's k/t3.c) (Part C1), before any run: verifies (pre-registered); now permission at the marked line, the third call
#include <cerastes.h>
#include <stddef.h>
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

int g(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int main(void)
{
  const char *p = "abc";
  eat(p);
  eat(p);
  eat(p);  // <- here
  eat(p);
  int v = g() + p[0];
  CERASTES_CHECK(v == 194);
  return v - 194;
}
