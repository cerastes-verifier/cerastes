// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 3: the Viper predicate holds the cell's field, so `unfold` gives back the value `fold` took (Silicon's snapshot); the getters of Part B build on it
// Pre-registered from record 0069 item 3 and 6, before any run; verifies in both modes (UNSURE: that the value written before `fold` is the value after `unfold`: Silicon's predicate snapshot; the only claim of this test)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

int main(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 7;
  CERASTES_FOLD(cell(c));
  CERASTES_UNFOLD(cell(c));
  CERASTES_CHECK(c->x == 7);
  free(c);
  return 0;
}
