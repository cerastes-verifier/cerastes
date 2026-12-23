// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::type[]
#include <cerastes.h>
#include <stddef.h>

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);
// end::type[]

// tag::use[]
static int differ(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1)
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(a) && i <= cerastes_strlen(b))
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] != 0 && a[i] == b[i]) {
    i++;
  }
  return a[i] == b[i] ? 0 : 1;
}

bool is_name(compare_fn *cmp, const char *name, const char *candidate)
    CERASTES_REQUIRES(cmp != NULL && cerastes_string(name) && cerastes_string(candidate))
    CERASTES_ENSURES(r, cerastes_string(name) && cerastes_string(candidate))
{
  return cmp(name, candidate) == 0;
}
// end::use[]

int main(void)
{
  return is_name(differ, "two", "two") ? 0 : 1;
}
