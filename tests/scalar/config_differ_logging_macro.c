// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6): a logging macro with `##__VA_ARGS__` and `INT_MAX` in an argument is read: a spelling alone is not refused.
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
  return LOG(1, INT_MAX);  // <- fails
}

int main(void)
{
  return 0;
}
