// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a named object is never a literal's array (record 0075 item 11 (e): the distinctness of K's block and a literal's holds in C and C++): a branch that needs a pointer to the literal equal to a pointer to K runs in no conforming execution, so a check(0) in it verifies (the branch is dead, not the program false). The branch here also needs s, a reads_range parameter, equal to the literal's pointer. The twin has the same check(0) outside the branch
// Pre-registered from record 0075 item 11 (e) (Audit C2's should-fix 4, probe g02_alias_vacuous.c) (Part C2), before any run: verifies in both modes (the audit's probe g02 verified it)
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = "abc";

int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(s, 4) && r == 0)
{
  const char *p = "abc";
  const char *q = K;
  if (p == q && s == p) {
    CERASTES_CHECK(0);
  }
  return 0;
}

int main(void)
{
  char buf[4] = "abc";
  return f(buf);
}
