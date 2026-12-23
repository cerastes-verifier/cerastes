// expect: verified
// expect: native-ok
// Pins: record 0076 items 1 and 12 (amends 0006 item 2): a contract on a typedef of a function type is the type's: an implementer meets it at its conversion and a call through a pointer of the type uses it
#include <cerastes.h>
#include <cstddef>

typedef int half(int x) CERASTES_REQUIRES(x >= 0);

int halve(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x / 2;
}

int use(half *h)
    CERASTES_REQUIRES(h != nullptr)
{
  return h(4);
}

int all()
{
  return use(halve);
}
