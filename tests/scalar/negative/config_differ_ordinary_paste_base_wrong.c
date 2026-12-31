// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_paste_base.c
// Pins: the twin of config_differ_ordinary_paste_base: the claim is false, so the accepted program is really verified as written.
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
    CERASTES_ENSURES(r, r == 4)
{
  return uart_tx + uart_rx;  // <- fails
}
