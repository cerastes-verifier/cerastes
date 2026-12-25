// expect: error check @ L17
// c-only: C++ requires an initializer of a `const` object
// twin: tests/memory/const_obj_local_arrays.c
// Pins: a `const` array and a `const` structure WITHOUT an initializer are frozen at their declaration (flags false): in a block, in a `switch` body and behind an early `return`; the only error is the `check` on one path, so a wrong amount at any exit on the other paths is a second error.  No positive: clang warns on a `const` object declared without a value, so none can carry native-ok
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int use(int n)
{
  if (n > 9) {
    CERASTES_CHECK(n > 10);  // <- here
  }
  if (n > 0) {
    return 0;
  }
  const int a[2];
  const struct P p;
  (void)a;
  (void)&p;
  switch (n) {
  case -1:;
    const int b[2];
    (void)b;
    break;
  }
  return 0;
}
