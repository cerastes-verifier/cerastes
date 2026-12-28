// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 11 (b) with record 0041 item 3: an external C++ pointer global whose value is unknown, and a `static` one reached by the escape rule, do not make K's values unknown
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified; an unused external `gp` draws no warning
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
const int *gp = K;
static const int *gq = K;
const int **pp = &gq;

int main()
{
  int a = K[1];
  CERASTES_CHECK(a == 2);
  return a - 2;
}
