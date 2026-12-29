// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `__typeof__` of a member that is not `const`, in a structure that has a `const` member, declares a plain object (record 0084 C7 refuses the type of a `const` member under `__typeof__` in C)
// Owed by S15's Audit K to the next full check (internal/handoff.md section 3)
#include <cerastes.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item s = {1, 2};
  __typeof__(s.count) x = 5;
  x = 6;
  CERASTES_CHECK(x == 6);
  return s.count + x;
}
