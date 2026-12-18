// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/lit_equal3_keep_repeat.c
// Pins: the same program with the final check claimed to be 195 (it is 194)
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
void look(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

int g(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int main(void)
{
  const char *p = "abc";
  look(p);
  look(p);
  look(p);
  look(p);
  int v = g() + p[0];
  CERASTES_CHECK(v == 195);  // <- here
  return v - 194;
}
