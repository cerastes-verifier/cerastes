// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: main lends "abc" to a callee that consumes the string atom, twice: main has no ensures to give anything back to, so it verifies
// Pre-registered from record 0075 item 10 (i) (Audit C1's k/t2.c) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

int main(void)
{
  eat("abc");
  eat("abc");
  return 0;
}
