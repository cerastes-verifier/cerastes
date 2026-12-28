// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `const` arrays of structures with a `const` member, static and local: nothing new, item 7's freeze and group
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static const struct item F[2] = {{1, 2}, {3, 4}};

int main(void)
{
  const struct item a[2] = {{5, 6}, {7, 8}};
  CERASTES_CHECK(F[1].id == 3 && F[1].count == 4 && a[1].id == 7 && a[0].count == 6);
  if (F[1].id != 3 || F[1].count != 4 || a[1].id != 7 || a[0].count != 6) {
    return 1;
  }
  return 0;  // end
}
