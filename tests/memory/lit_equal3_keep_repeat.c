// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same repeated lends to a callee that KEEPS the atom (requires and ensures cerastes_string): each call gives its share back, so the holder keeps its group
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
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
  CERASTES_CHECK(v == 194);
  return v - 194;
}
