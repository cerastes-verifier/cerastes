// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/scalar/config_differ_logging_macro.c
// Pins: the twin of config_differ_logging_macro: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <limits.h>

#define LOG(level, ...) log_at(level, ##__VA_ARGS__)

int log_at(int level, int value)
    CERASTES_ENSURES(r, r == value)
{
  (void)level;
  return value;
}

int f(void)
    CERASTES_ENSURES(r, r == INT_MAX)
{
  return LOG(1, INT_MAX - 1);  // <- fails
}

int main(void)
{
  return 0;
}
