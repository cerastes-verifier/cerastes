#include <cerastes.h>
#include <climits>
#include <cstddef>

void sub_rev_bad()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).subseq(2, 1).size() == 0);
}
void sub_past_bad()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).subseq(1, 4).size() == 3);
}
void sub_ok()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).subseq(1, 3).size() == 2);
}
void front_bad()
{
  CERASTES_CHECK(cerastes::seq<int>().front() <= INT_MAX);
}
void first_bad()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2).first(3).size() == 2);
}
CERASTES_PURE int back_bad(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 100)
{
  return s.back();
}
CERASTES_PURE int back_ok(cerastes::seq<int> s)
    CERASTES_REQUIRES(0 < s.size() && s.size() < 100)
{
  return s.back();
}
void last_bad()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2).last(3).size() == 2);
}
void index_bad()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2)[2] >= INT_MIN);
}
int main()
{
  return 0;
}
