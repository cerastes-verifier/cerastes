// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: S3: an initialization marker on a table of function pointers, as on a table of enumerations: an `owning` member that points into a table, null here
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

struct reg
{
  CERASTES_OWNING unop *tab;
  int n;
};

int main(void)
{
  struct reg r = {NULL, 0};
  return r.tab == NULL;
}
