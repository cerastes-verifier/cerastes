// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that returns a literal: the result is a constant Ref whose holder knows nothing more (item 10); returning it verifies in the callee (CORRECTED in the spec after the first run on frozen/c1: nothing calls `name`, because ANY call of a function that returns a pointer, even one whose value is discarded (`name();`, `(void)name();`), is a `lifetime` error at the call, a rule older than C1 (probes c.c, r1.c, r2.c); go-c1.md D3: `return "abc"` is built; the callee names the block and holds its group, the caller learns nothing)
// Pre-registered from record 0075 item 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
const char *name(void)
{
  return "abc";
}

const char *tail(void)
{
  return &"abc"[1];
}

int unrelated(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
