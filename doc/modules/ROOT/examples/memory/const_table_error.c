// expect: error out-of-bounds @ L22
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/const_table.c
// The loop goes one entry too far: the table has three entries, and the fourth read is outside it.
// tag::source[]
#include <cerastes.h>

struct price {
  int code;
  int cents;
};

static const struct price prices[3] = {{10, 250}, {20, 125}, {30, 600}};

int find(int code)
    CERASTES_ENSURES(r, -1 <= r && r <= 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i <= 3) {                            // <= where < belongs
    if (prices[i].code == code) {             // <- reads prices[3]
      return i;
    }
    i = i + 1;
  }
  return -1;
}

int main(void)
{
  return find(20) < 0;
}
// end::source[]
