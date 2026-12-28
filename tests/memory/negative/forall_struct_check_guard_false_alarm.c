// expect: error uninitialized @ L26
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_writes.c
// Pins: 0082 item 1 (listed false alarm, pinned): in a check, a guard that reads one member does not narrow the rows of the member behind it, so `!p[i].used || p[i].v >= 0` asks `.v` written in every element, also where `.used` is false (the program reads v[1].v nowhere and is correct)
// Pre-registered from record 0082 item 1, before the code: the one error (false alarm, fail closed); its first run also reported `out-of-bounds` (the range guard went with the member guard), repaired in this session before it landed
#include <cerastes.h>
#include <stddef.h>

struct I {
  bool used;
  int v;
};

CERASTES_PURE bool used_nonneg(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !p[k].used || p[k].v >= 0;
}

int sparse(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[0].v = 1;
  v[1].used = false;
  CERASTES_CHECK(cerastes_forall(used_nonneg, v, 2));  // <- here
  return v[1].used ? 1 : 0;
}
