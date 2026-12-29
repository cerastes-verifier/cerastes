// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L49
// twin: tests/memory/null_path_written_list.cpp
// Not tied: the value it claims is 1 under libstdc++ and under libc++.
// Pins: question 2033: reject_system_index_bound_wrong.cpp with another enumerator of a library header, `std::round_to_nearest` of `<limits>` (1 in both libraries), so that the rule is pinned on the default library too.
// Each claim is 1, the value in both libraries, so only the refusal fails the test.
#include <limits>
#include <cerastes.h>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::round_to_nearest

// bound3
namespace bound
{
int f()
    CERASTES_ENSURES(r, r == 4)
{
  int a[EC];  // <- here
  return (int)sizeof(a);
}
}

// case1
namespace case_label
{
constexpr int T[3] = {7, 1, 7};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 5)
{
  switch (n)
  {
    case T[EC]:  // <- here
      return 5;
    default:
      return 6;
  }
}
}

// a string's element
namespace string_element
{
constexpr char s[4] = "abc";
int f()
    CERASTES_ENSURES(r, r == 'b')
{
  constexpr char x = s[EC];  // <- here
  return x;
}
}
