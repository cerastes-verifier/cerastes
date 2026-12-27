// expect: verified
// expect: native-ok
// Pins: record 0020, question 1609: every form of the closed list is accepted in the bound of an array type: in a declared array, under `sizeof`, in a typedef, a member and a parameter
#include <cerastes.h>

enum Count { three = 3 };
constexpr int four = 4;
const int five = 5;
#define TWICE(x) ((x) * 2)

struct Holder
{
  int in_a_member[TWICE(three) - 4 + 1];
};

int in_a_parameter([[maybe_unused]] int a[sizeof(int)])
    CERASTES_REQUIRES(cerastes::owns_range(a, 4))
    CERASTES_ENSURES(cerastes::owns_range(a, 4))
{
  return 0;
}

int in_declared_arrays()
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] int literal[4] = {};
  [[maybe_unused]] int character['a' - 'a' + 2] = {};
  [[maybe_unused]] int boolean[true + false + 1] = {};
  [[maybe_unused]] int enumerator[three] = {};
  [[maybe_unused]] int named[four + five] = {};
  [[maybe_unused]] int of_a_type[sizeof(int) + alignof(int)] = {};
  [[maybe_unused]] int of_an_object[sizeof literal / sizeof literal[0]] = {};
  [[maybe_unused]] int arithmetic[+(7 - 2) * 4 / 2 % 7 - -1] = {};
  [[maybe_unused]] int shifts[(1 << 3) >> 1] = {};
  [[maybe_unused]] int comparisons[(1 < 2) + (2 <= 2) + (3 > 2) + (3 >= 3) + (1 == 1) + (1 != 2)] = {};
  [[maybe_unused]] int bits[(~0 & 3) | (1 ^ 2)] = {};
  [[maybe_unused]] int logical[(true && !false) || false] = {};
  [[maybe_unused]] int conditional[four > three ? 2 : 1] = {};
  [[maybe_unused]] int casts[static_cast<int>(3L) + (int)'b' - int(97U) + (char)1] = {};
  [[maybe_unused]] int macro[TWICE(TWICE(sizeof(char)))] = {};
  const int local = four + 2;
  [[maybe_unused]] int of_a_local[local] = {};
  [[maybe_unused]] int of_a_string[sizeof "ab"] = {};
  [[maybe_unused]] int of_operands[sizeof local + sizeof(literal[0])] = {};
  return (int)(sizeof of_an_object / sizeof(int));
}

constexpr int sizes[2] = {2, 3};

int an_element_of_a_constant_array()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(((int (*)[sizes[1]])0)[0][0]);
}

int under_sizeof()
    CERASTES_ENSURES(r, r == 4)
{
  int element = (int)sizeof(((int (*)[TWICE(three) + four])0)[0][0]);
  CERASTES_CHECK(element == 4);
  [[maybe_unused]] int whole = (int)sizeof(int[TWICE(three) - four]);
  CERASTES_CHECK(whole == 8);
  return element;
}

int in_a_typedef()
    CERASTES_ENSURES(r, r == 0)
{
  typedef int Row[four > three ? five : 1];
  Row row = {};
  return row[4];
}
