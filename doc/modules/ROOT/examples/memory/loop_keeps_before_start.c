// expect: verified
// expect: native-ok
// mode: c23, c++20
// A loop whose index only goes up keeps the elements of an array of structures below the value the index had when the loop was entered (record 0085).
// tag::source[]
#include <cerastes.h>

struct entry {
  int key;
  int value;
};

int header_key(void)
    CERASTES_ENSURES(r, r == 100)
{
  struct entry table[4] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}};
  table[0].key = 100;
  int i;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  for (i = 1; i < 4; ++i) {
    table[i].key = i;
  }
  return table[0].key;
}
// end::source[]
