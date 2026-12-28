// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `owns(p->count) && reads(p->id)`: the caller keeps the value of the `const` member without an equality in the `ensures`
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p->count) && cerastes_reads(p->id) && 0 <= p->count && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(p->count) && cerastes_reads(p->id) && p->count == cerastes_old(p->count) + 1)
{
  p->count++;
}

int main(void)
{
  struct item a = {1, 2};
  bump(&a);
  CERASTES_CHECK(a.id == 1 && a.count == 3);
  if (a.id != 1 || a.count != 3) {
    return 1;
  }
  return 0;  // end
}
