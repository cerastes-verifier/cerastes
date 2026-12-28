// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 items 3 and 11: the block's address behind a written cast that drops `const` is its address
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: whether the initializer's cast is read
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int *gp = (int *)K;
static int *const cp = (int *)K;

int main(void)
{
  int a = gp[1];
  int b = cp[2];
  CERASTES_CHECK(a == 2 && b == 3);
  return a + b - 5;
}
