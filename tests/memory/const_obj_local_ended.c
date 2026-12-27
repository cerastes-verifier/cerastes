// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a frozen scalar, array and structure are read through a pointer to `const` inside their blocks, and the pointer is retargeted before a read after the block
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int scalar(void)
    CERASTES_ENSURES(res, res == 4)
{
  int r = 0;
  const int *p = &r;
  {
    const int k = 4;
    p = &k;
    r = *p;
    p = &r;
  }
  return *p;
}

int array(void)
    CERASTES_ENSURES(res, res == 4)
{
  int r = 0;
  const int *p = &r;
  {
    const int a[2] = {4, 5};
    p = a;
    r = *p;
    p = &r;
  }
  return *p;
}

int member(void)
    CERASTES_ENSURES(res, res == 5)
{
  int r = 0;
  const int *p = &r;
  {
    const struct P s = {4, 5};
    p = &s.y;
    r = *p;
    p = &r;
  }
  return *p;
}
