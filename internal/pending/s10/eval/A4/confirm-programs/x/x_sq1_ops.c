#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

// an index at the length, and after
void at_len_bad(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), 3) == 0);
}
void at_neg_bad(int i)
    CERASTES_REQUIRES(i == -1)
{
  (void)i;
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), i) == 0);
}
// the same index outside on both sides: equal whatever it is
void at_same_bad(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), 7) == cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), 7));
}
// a value outside int's range by the element range
void at_range_bad(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_empty(int), 0) <= INT_MAX);
}
void at_ok(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), 2) == 3);
}
// take and drop past the end
void take_bad(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2), 5)) == 2);
}
void drop_bad(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_drop(cerastes_seq_of(int, 1, 2), 5)) == 0);
}
void drop_end_ok(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_drop(cerastes_seq_of(int, 1, 2), 2)) == 0);
}
void take_neg_bad(int n)
    CERASTES_REQUIRES(n < 0)
{
  (void)n;
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2), n)) == 0);
}
// under a short circuit whose guard does not exclude the index
void guard_bad(size_t i)
    CERASTES_REQUIRES(i <= 3)
{
  (void)i;
  CERASTES_CHECK(i > 3 || cerastes_seq_at(cerastes_seq_of(int, 5, 5, 5), i) == 5);
}
void guard_ok(size_t i)
    CERASTES_REQUIRES(i <= 3)
{
  (void)i;
  CERASTES_CHECK(i >= 3 || cerastes_seq_at(cerastes_seq_of(int, 5, 5, 5), i) == 5);
}
// in a pure function: its requires lets the index be the length
CERASTES_PURE int pick_bad(cerastes_seq(int) s, size_t i)
    CERASTES_REQUIRES(i <= cerastes_seq_len(s))
{
  return cerastes_seq_at(s, i);
}
CERASTES_PURE int pick_ok(cerastes_seq(int) s, size_t i)
    CERASTES_REQUIRES(i < cerastes_seq_len(s))
{
  return cerastes_seq_at(s, i);
}
// in a contract clause of a pure function
CERASTES_PURE int ens_bad(cerastes_seq(int) s)
    CERASTES_ENSURES(r, r == 0 || cerastes_seq_at(s, 0) == cerastes_seq_at(s, 0))
{
  return cerastes_seq_len(s) == 0 ? 0 : 1;
}
// in a lemma: out of range in the ensures, and in a ghost local
CERASTES_LEMMA(void lem_bad(cerastes_seq(int) s)
    CERASTES_ENSURES(cerastes_seq_at(s, 0) >= INT_MIN)
{
})
void ghost_bad(void)
{
  CERASTES_GHOST(int g = cerastes_seq_at(cerastes_seq_of(int, 1), 1));
  CERASTES_CHECK(g >= INT_MIN);
}
// false facts about values and lengths
void value_bad(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_concat(cerastes_seq_of(int, 1, 2), cerastes_seq_of(int, 3)), 2) == 2);
}
void equal_bad(void)
{
  CERASTES_CHECK(cerastes_seq_of(int, 1, 2) == cerastes_seq_of(int, 2, 1));
}
void dropvalue_bad(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_drop(cerastes_seq_of(int, 1, 2, 3), 1), 0) == 1);
}
int main(void)
{
  return 0;
}

struct s10cell {
  int x;
};

CERASTES_PREDICATE bool s10cell(struct s10cell *c)
{
  return cerastes_owns_block(c);
}

void s10cell_touch(struct s10cell *c)
    CERASTES_REQUIRES(s10cell(c))
    CERASTES_ENSURES(s10cell(c))
{
  CERASTES_UNFOLD(s10cell(c));
  c->x = 1;
  CERASTES_FOLD(s10cell(c));
}
