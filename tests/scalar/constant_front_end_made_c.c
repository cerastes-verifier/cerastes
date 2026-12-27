// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0020, question 1614: the constants that the front end makes of its own stay accepted in C: an enumerator without a written value, an implicit zero, `{}`, `NULL`, `nullptr`, `true`, a character, `sizeof`, a string's length and a braced list's length as a bound, the macros of `<limits.h>`, `<stdint.h>` and `<stdio.h>`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum Color { red, green, blue };

[[maybe_unused]] static const int zero_filled[4] = {1};
[[maybe_unused]] static const int enumerators[3] = {red, green, blue};
[[maybe_unused]] static const int library_values[3] = {INT_MAX, -1, EOF};
[[maybe_unused]] static const int from_sizeof[2] = {sizeof(int), sizeof(char)};
[[maybe_unused]] static const int from_list[] = {4, 5, 6};
[[maybe_unused]] static const char text[] = "abc";

static_assert(blue == 2, "the third");

struct Pair { int first; int second; };
struct Triple { int values[3]; };

int of_global_arrays(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK(zero_filled[3] == 0);
  CERASTES_CHECK(enumerators[2] == 2);
  CERASTES_CHECK(library_values[0] == INT_MAX && library_values[2] == -1);
  CERASTES_CHECK(from_sizeof[0] == 4 && from_list[2] == 6);
  CERASTES_CHECK(text[3] == 0 && sizeof(text) == 4);
  return zero_filled[0];
}

int of_case_labels(int n)
    CERASTES_REQUIRES(n == 2)
    CERASTES_ENSURES(r, r == 9)
{
  switch (n)
  {
    case blue:
      return 9;
    case sizeof(long):
    case 'A':
    case INT_MAX:
    case EOF:
      return 0;
    default:
      return 1;
  }
}

int of_bounds(void)
    CERASTES_ENSURES(r, r == 18)
{
  [[maybe_unused]] int by_enumerator[blue] = {0};
  [[maybe_unused]] int by_sizeof[sizeof(int)] = {0};
  [[maybe_unused]] int by_boolean[true + 1] = {0};
  [[maybe_unused]] int by_library[CHAR_BIT - 5] = {0};
  [[maybe_unused]] char by_string[] = "abc";
  [[maybe_unused]] int by_list[] = {1, 2, 3};
  return (int)(sizeof by_enumerator / sizeof(int) + sizeof by_sizeof / sizeof(int) + sizeof by_boolean / sizeof(int) +
               sizeof by_library / sizeof(int) + sizeof by_string + sizeof by_list / sizeof(int)) - by_list[0] + 1;
}

int of_named_constants(void)
    CERASTES_ENSURES(r, r == 9)
{
  const int of_a_type = sizeof(int);
  const int library = INT8_MAX;
  static const int table[3] = {blue};
  CERASTES_CHECK(table[1] == 0 && library == 127);
  return of_a_type + table[0] + (library == 127) + blue;
}

int of_structures(void)
    CERASTES_ENSURES(r, r == 6)
{
  struct Pair braces = {sizeof(int), red};
  struct Triple array = {{green, sizeof(char)}};
  CERASTES_CHECK(braces.second == 0 && array.values[2] == 0);
  return braces.first + array.values[0] + array.values[1];
}

int of_pointers(void)
    CERASTES_ENSURES(r, r == 2)
{
  int* from_nullptr = nullptr;
  int* from_null = NULL;
  int sum = 0;
  if (from_nullptr == nullptr)
  {
    sum += 1;
  }
  if (from_null == 0)
  {
    sum += 1;
  }
  return sum;
}

int of_loops(void)
    CERASTES_ENSURES(r, r == (int)sizeof(int))
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= (int)sizeof(int) && s == i)
  CERASTES_DECREASES((int)sizeof(int) - i)
  for (i = 0; i < (int)sizeof(int); ++i)
  {
    ++s;
  }
  return s;
}

int main(void)
{
  return of_global_arrays() + of_case_labels(2) + of_bounds() + of_named_constants() + of_structures() + of_pointers() + of_loops() - 49;
}
