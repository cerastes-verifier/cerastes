// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1e and question 2345: a negated ordering between two complete objects that the function can tell apart holds (a local scalar against a local array)
// Pre-registered from record 0088 item 1 (M4.8 session 1, test-mutator-H-4), before any run of the file: verifies
#include <cerastes.h>

void against(void)
{
  int u = 0;
  int ga[4] = {0, 0, 0, 0};
  int *p = &u;
  int *q = ga;
  CERASTES_CHECK(!(p < q));
  (void)!p;
  (void)!q;
}
