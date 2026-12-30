// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_loop_before_keep.c
// Pins: 0087 item 5: a callee keeps a share of a member of an element of a `const` array of structures, then a loop reads another member: `permission` at the loop (before: an internal error). The program is correct and is refused: `main` need not give the share back, and the loop asks for it (record 0087 item 5, questions 1925 (a) and 2207)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

// Keeps a share of the cell it is lent and gives the liveness cell back.
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

struct P {
  int a;
  int b;
};

static const struct P T_[2] = {{1, 2}, {3, 4}};

int main(void)
{
  keep_slot(&T_[1].a);
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && 0 <= s && s <= 1)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {  // <- here
    if (T_[i].b == 4) {
      s = 1;
    }
    i++;
  }
  return s;
}
