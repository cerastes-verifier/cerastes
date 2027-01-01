#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void bad(cerastes_seq(int) s)
    CERASTES_ENSURES(false)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  bad(cerastes_seq_drop(s, 0));
})
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_GHOST(bad(cerastes_seq_empty(int)));
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
