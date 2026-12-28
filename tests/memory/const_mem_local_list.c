// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an automatic structure with a `const` member and a braced list: the member is read, its address taken, the other member written
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item a = {1, 2};
  const int *q = &a.id;
  int sum = a.id + a.count;
  a.count++;
  CERASTES_CHECK(sum == 3 && *q == 1 && a.id == 1 && a.count == 3);
  if (sum != 3 || *q != 1 || a.id != 1 || a.count != 3) {
    return 1;
  }
  return 0;  // end
}
