// audit B probe: an enumeration operand of p += e (must be rejected), and a structure pointer stepped (should verify; wrong twin w fails)
#include <cerastes.h>
#include <stddef.h>

enum E { E0, E1, E2 };

struct P {
  int x;
  int y;
};

int en(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  enum E e = E1;
  p += e;
  return *p;
}
