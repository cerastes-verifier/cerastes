// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: `base##_##n` with <string.h>, enumerators named from two parts.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <string.h>

#define REG(base, n) base##_##n

enum
{
  REG(uart, tx) = 1,
  REG(uart, rx) = 2
};

int main(void)
    CERASTES_ENSURES(r, r == 3)
{
  return uart_tx + uart_rx;  // <- fails
}
