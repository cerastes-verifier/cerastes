// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (iv) and (v): a member template of `cerastes::seq` keeps its written list, `cerastes::seq<..>` takes a member type of a library template's instance, `cerastes::old` is written without a list, and a contract written again with a plain typedef's name is accepted, as is a predicate of <cerastes.h> written without a list. The twins are negative/template_list_old_explicit.cpp and negative/template_list_contract_again.cpp.
#include <cerastes.h>
#include <type_traits>
#include <vector>

void a_member_template_of_seq()
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).first<unsigned char>(2) == cerastes::seq<int>(1, 2));
}

void a_sequence_of_a_member_type()
{
  CERASTES_CHECK(cerastes::seq<std::vector<std::vector<int>>::size_type>{}.size() == 0);
}

int old_without_a_list(int n)
    CERASTES_ENSURES(r, r == cerastes::old(n))
{
  return n;
}

using CI = const int;

int pick(int (*p)(CI));

int written_again(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(CI))nullptr))));
int written_again(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(CI))nullptr)))) { (void)n; return 4; }

int through_a_pointer(int* p)
    CERASTES_REQUIRES(cerastes::owns(*p))
    CERASTES_ENSURES(r, r == 1 && cerastes::owns(*p))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(i <= 1 && cerastes::owns(*p))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    ++i;
  }
  return i;
}
