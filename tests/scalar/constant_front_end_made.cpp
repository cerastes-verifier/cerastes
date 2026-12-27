// expect: verified
// expect: native-ok
// verify-options: -DFROM_THE_COMMAND_LINE=6
// Pins: record 0020, question 1614: the constants that the front end makes of its own stay accepted: an enumerator without a written value, an implicit zero, `{}`, `NULL`, `nullptr`, `true`, a character, `sizeof`, a string's length and a braced list's length as a bound, a macro of the library's headers and of `-D`, a negative and a cast literal, `EOF`, a value of `<cstdint>`, in every place that a constant stands
#include <cerastes.h>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>

#ifndef FROM_THE_COMMAND_LINE
#define FROM_THE_COMMAND_LINE 6
#endif

enum Color { red, green, blue };
enum class Level { low, middle = 5, high };
enum { anonymous_first, anonymous_second };

[[maybe_unused]] constexpr int zero_filled[4] = {1};
[[maybe_unused]] constexpr int empty_braces[3] = {};
[[maybe_unused]] constexpr int enumerators[3] = {red, green, blue};
[[maybe_unused]] constexpr int library_values[4] = {INT_MAX, -1, static_cast<int>('a'), EOF};
[[maybe_unused]] constexpr int booleans[2] = {true, false};
[[maybe_unused]] constexpr int from_sizeof[2] = {sizeof(int), sizeof(long)};
[[maybe_unused]] const int from_list[] = {4, 5, 6};
[[maybe_unused]] constexpr char text[] = "abc";
[[maybe_unused]] constexpr std::int32_t fixed_width = INT32_MAX;
[[maybe_unused]] constexpr int from_command_line[1] = {FROM_THE_COMMAND_LINE};
[[maybe_unused]] constexpr int negative_cast[2] = {-7, static_cast<int>(8U)};

static_assert(blue == 2);
static_assert(sizeof(zero_filled) == 4 * sizeof(int));
static_assert(anonymous_second == 1);

struct Pair { int first; int second; };
struct Triple { int values[3]; };

int of_global_arrays()
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK(zero_filled[3] == 0);
  CERASTES_CHECK(empty_braces[2] == 0);
  CERASTES_CHECK(enumerators[2] == 2);
  CERASTES_CHECK(library_values[0] == INT_MAX && library_values[1] == -1);
  CERASTES_CHECK(library_values[2] == 97 && library_values[3] == -1);
  CERASTES_CHECK(booleans[0] == 1 && booleans[1] == 0);
  CERASTES_CHECK(from_sizeof[0] == 4 && from_sizeof[1] == 8);
  CERASTES_CHECK(from_list[2] == 6 && sizeof(from_list) == 3 * sizeof(int));
  CERASTES_CHECK(text[3] == 0 && sizeof(text) == 4);
  CERASTES_CHECK(fixed_width == 2147483647);
  CERASTES_CHECK(from_command_line[0] == 6);
  CERASTES_CHECK(negative_cast[0] == -7 && negative_cast[1] == 8);
  return zero_filled[0];
}

int of_enumerators(int n)
    CERASTES_REQUIRES(n == 2)
    CERASTES_ENSURES(r, r == 11)
{
  Color c = static_cast<Color>(n);
  int sum = 0;
  switch (c)
  {
    case blue:
      sum += 2;
      break;
    default:
      break;
  }
  switch (n)
  {
    case anonymous_second + 1:
      sum += 3;
      break;
    default:
      break;
  }
  return sum + static_cast<int>(Level::high) + anonymous_first;
}

int of_case_labels(int n)
    CERASTES_REQUIRES(n == 4)
    CERASTES_ENSURES(r, r == 7)
{
  switch (n)
  {
    case sizeof(int):
      return 7;
    case 'A':
    case INT_MAX:
    case -3:
    case static_cast<int>(9U):
    case EOF:
      return 0;
    default:
      return 1;
  }
}

int of_bounds()
    CERASTES_ENSURES(r, r == 27)
{
  [[maybe_unused]] int by_enumerator[blue] = {};
  [[maybe_unused]] int by_sizeof[sizeof(int)] = {};
  [[maybe_unused]] int by_character['b' - 'a' + 1] = {};
  [[maybe_unused]] int by_boolean[true + 1] = {};
  [[maybe_unused]] int by_command_line[FROM_THE_COMMAND_LINE] = {};
  [[maybe_unused]] int by_library[CHAR_BIT - 5] = {};
  [[maybe_unused]] char by_string[] = "abcde";
  [[maybe_unused]] int by_list[] = {1, 2, 3};
  return static_cast<int>(sizeof by_enumerator / sizeof(int) + sizeof by_sizeof / sizeof(int) + sizeof by_character / sizeof(int) +
                          sizeof by_boolean / sizeof(int) + sizeof by_command_line / sizeof(int) + sizeof by_library / sizeof(int) +
                          sizeof by_string + sizeof by_list / sizeof(int) - 1) + by_list[0] - 1;
}

int of_named_constants()
    CERASTES_ENSURES(r, r == 8)
{
  constexpr int of_a_type = sizeof(int);
  const int character = 'a' - 'a';
  constexpr int boolean = true;
  const int library = CHAR_BIT;
  constexpr std::uint8_t narrow = UINT8_MAX;
  static_assert(of_a_type == 4);
  static_assert(narrow == 255);
  return of_a_type + character + boolean + library - 5;
}

int of_static_local_arrays()
    CERASTES_ENSURES(r, r == 2)
{
  static constexpr int table[4] = {sizeof(char), 0, blue};
  [[maybe_unused]] static const int filled[3] = {};
  CERASTES_CHECK(table[1] == 0 && table[3] == 0 && filled[2] == 0);
  return table[2];
}

int of_structures()
    CERASTES_ENSURES(r, r == 6)
{
  Pair from_braces {sizeof(int), red};
  Pair empty {};
  Triple array {{anonymous_second, sizeof(char)}};
  CERASTES_CHECK(from_braces.second == 0 && empty.first == 0 && array.values[2] == 0);
  return from_braces.first + empty.second + array.values[0] + array.values[1];
}

int of_pointers()
    CERASTES_ENSURES(r, r == 3)
{
  int* from_nullptr = nullptr;
  int* from_null = NULL;
  int* from_braces {};
  int sum = 0;
  if (from_nullptr == nullptr)
  {
    sum += 1;
  }
  if (from_null == nullptr)
  {
    sum += 1;
  }
  if (from_braces == NULL)
  {
    sum += 1;
  }
  return sum;
}

int of_value_initialization()
    CERASTES_ENSURES(r, r == 0)
{
  int x {};
  bool b {};
  char c {};
  unsigned u {};
  Color e {};
  return x + static_cast<int>(u) + (b ? 1 : 0) + c + static_cast<int>(e);
}

int with_default(int x = static_cast<int>(sizeof(int)) + blue)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int of_default_arguments()
    CERASTES_ENSURES(r, r == 6)
{
  return with_default();
}

int of_loops_and_contracts([[maybe_unused]] int n)
    CERASTES_REQUIRES(n == blue)
    CERASTES_ENSURES(r, r == static_cast<int>(sizeof(int)))
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= static_cast<int>(sizeof(int)) && s == i)
  CERASTES_DECREASES(static_cast<int>(sizeof(int)) - i)
  for (i = 0; i < static_cast<int>(sizeof(int)); ++i)
  {
    ++s;
  }
  CERASTES_CHECK(s == CHAR_BIT / blue);
  return s;
}

int main()
{
  return of_global_arrays() + of_enumerators(2) + of_case_labels(4) + of_bounds() + of_named_constants() + of_static_local_arrays() +
         of_structures() + of_pointers() + of_value_initialization() + of_default_arguments() + of_loops_and_contracts(blue) - 75;
}
