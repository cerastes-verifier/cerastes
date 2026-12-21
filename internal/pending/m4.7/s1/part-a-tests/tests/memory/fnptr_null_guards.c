// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 6: `f != NULL`, `f` as a condition, `!f`, `f ? f(x) : 0` and `f != NULL && f(x)` each give the call its `fp != NULL`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int by_compare(int (*f)(int), int x)
{
  if (f != NULL) {
    return f(x);
  }
  return 0;
}

int by_truth(int (*f)(int), int x)
{
  if (f) {
    return f(x);
  }
  return 0;
}

int by_not(int (*f)(int), int x)
{
  if (!f) {
    return 0;
  }
  return f(x);
}

int by_arm(int (*f)(int), int x)
{
  return f ? f(x) : 0;
}

int by_and(int (*f)(int), int x)
{
  return f != NULL && f(x) > 0;
}

int use(int x)
{
  return by_compare(inc, x) != 0 && by_truth(NULL, x) == 0 && by_not(inc, x) != 0 && by_arm(NULL, x) == 0 && by_and(inc, x) != 0;
}
