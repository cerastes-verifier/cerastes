// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4, 5: a function declared and not defined, with no contract, as an implementer: its trusted method is called
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: whether the declared-only function as an implementer is Part A or Part X
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int ext(int x);

int use(void)
{
  int (*p)(int) = ext;
  return p(1);
}
