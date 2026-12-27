// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `static const` array of an enumeration: its values, the zero-filled element, a holder that calls a holder, a range lend
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const enum color C[4] = {BLUE, GREEN, BLUE};

static int code(const enum color *p, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && 0 <= i && i < 4)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == (p[i] == BLUE ? 1 : 0))
{
  return p[i] == BLUE ? 1 : 0;
}

int low(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == (C[i] == BLUE ? 1 : 0))
{
  return code(C, i);
}

int high(void)
    CERASTES_ENSURES(r, r == 1)
{
  return low(0) + low(1) + low(3);
}

int main(void)
{
  int n = high();
  CERASTES_CHECK(C[0] == BLUE && C[1] == GREEN && C[2] == BLUE && C[3] == RED);
  return n - 1;
}
