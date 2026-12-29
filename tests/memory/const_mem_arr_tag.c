// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an element's own `const int tag[2]` is kept in a loop that writes the other member
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int tag[2];
  int count;
};

int main(void)
{
  struct item a[2] = {{{1, 2}, 0}, {{3, 4}, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    a[i].count = i;
    i++;
  }
  CERASTES_CHECK(a[1].tag[0] == 3 && a[0].tag[1] == 2);
  int k = a[0].count;
  if (k < 0) { return 1; }
  return 0;
}
