// expect: verified
// expect: native-ok
// mode: c23, c++20
// A static const table of structures is read-only storage: a function searches it in a loop, and its contract names the entry that was found.
// Derived from tests/memory/const_arr_table.c.
// tag::source[]
#include <cerastes.h>

struct price {
  int code;
  int cents;
};

static const struct price prices[3] = {{10, 250}, {20, 125}, {30, 600}};

int find(int code)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r < 3 && prices[r].code == code))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (prices[i].code == code) {             // each entry holds the values written in the table
      return i;
    }
    i = i + 1;
  }
  return -1;
}

int main(void)
{
  int at = find(20);
  CERASTES_CHECK(at == -1 || prices[at].code == 20);   // what the contract promises
  CERASTES_CHECK(prices[1].cents == 125);
  return at < 0;
}
// end::source[]
