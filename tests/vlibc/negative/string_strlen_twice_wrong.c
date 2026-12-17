// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_twice.c
// Pins: 0075 item 14 and the Viper lint's string-call relaxation: the twin of string_strlen_twice.c with ONE seeded fault, an off-by-one in the `size_t` bound of the postcondition (`r < 1998`: two strings of 999 characters give 1998): postcondition at the return, both calls' rows in the one full expression as in the twin
// Pre-registered from record 0075 items 12 to 14 and the lint's relaxation (session 3, test-mutator-10), before any run: `error postcondition` at the return (the sum can reach 1998; reasoned, no run yet)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

size_t total_len(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && cerastes_strlen(a) < 1000 && cerastes_strlen(b) < 1000)
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(a) + cerastes_strlen(b) && r < 1998)
{
  return strlen(a) + strlen(b);  // <- here
}
