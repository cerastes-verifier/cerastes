// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 with record 0041 item 3: a function pointer and a structure member of internal linkage without an initializer are null at the start of `main`
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x);

struct ops {
  step_fn *cb;
};

static step_fn *hook;
static struct ops gs;

int main(void)
{
  CERASTES_CHECK(hook == NULL && gs.cb == NULL);
  return (hook != NULL) + (gs.cb != NULL);
}
