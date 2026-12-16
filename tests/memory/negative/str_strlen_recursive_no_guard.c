// expect: error out-of-bounds @ L15
// mode: c23, c++20
// twin: tests/memory/str_strlen_recursive.c
// Pins: 0075 item 6 (ii): rec(s + 1) with no test of s[0]: the row 1 <= strlen(s) fails when the string is empty
// Pre-registered from record 0075 item 6 (ii) (Part B), before any run: out-of-bounds at the marked line
// Pre-run correction (first run, question 160): the program, not the expect: with the weak postcondition (string only) the sum 1 + rec(s + 1) also reported the unsigned-addition overflow at the line; the requires bounds the length (<= 100) and the ensures states r == strlen(s), so the one error left is the row 1 <= strlen(s)
#include <cerastes.h>
#include <stddef.h>

size_t rec(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= 100)
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
    CERASTES_DECREASES(cerastes_strlen(s))
{
  return 1 + rec(s + 1);  // <- here
}
