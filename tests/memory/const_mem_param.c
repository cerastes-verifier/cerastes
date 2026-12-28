// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure with a `const` member passed by value: the parameter's copy holds the member at the const share
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int sum(struct item s)
    CERASTES_REQUIRES(0 <= s.id && s.id <= 100 && 0 <= s.count && s.count <= 100)
    CERASTES_ENSURES(r, r == s.id + s.count)
{
  const int *q = &s.id;
  CERASTES_CHECK(*q == s.id);
  return *q + s.count;
}

int main(void)
{
  struct item a = {4, 5};
  int t = sum(a);
  CERASTES_CHECK(t == 9 && a.id == 4);
  if (t != 9 || a.id != 4) {
    return 1;
  }
  return 0;  // end
}
