// expect: verified
// expect: native-ok
// mode: c23, c++20
// A `const` local is lent to a function that reads it, and keeps its values.
#include <cerastes.h>

// tag::source[]
struct limits {
  int low;
  int high;
};

int clamp(int x, const struct limits *l)
    CERASTES_REQUIRES(cerastes_reads(*l) && l->low <= l->high)
    CERASTES_ENSURES(r, cerastes_reads(*l) && r >= l->low && r <= l->high)
{
  if (x < l->low) {
    return l->low;
  }
  if (x > l->high) {
    return l->high;
  }
  return x;
}

int main()
{
  const struct limits percent = {0, 100};
  int a = clamp(250, &percent);
  int b = clamp(-3, &percent);
  CERASTES_CHECK(a <= 100 && b >= 0);
  CERASTES_CHECK(percent.high == 100);
  return a >= b ? 0 : 1;
}
// end::source[]
