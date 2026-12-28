// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L49
// twin: tests/memory/null_path_written_list.cpp
// verify-options: --stdlib=libc++
// Pins: question 2033: an enumerator of a library header in an array's bound, in a `case` label and as the index of a string's element. Each claim is the value
// that the front end's library gives (1), so only the refusal fails the test. Tied to libc++ (record 0083 item 9): `std::regex_constants::error_collate`, the value it claims, is 1 under libc++ and 0 under libstdc++.
#include <regex>
#include <cerastes.h>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::regex_constants::error_collate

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
