// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: C9.9: a contract type over a pointer to a structure completed after the typedef, kept in a member of that structure; the contract is read at the call (it does not read `*self`: the front end refuses that over an incomplete structure)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct widget;

typedef int cb_fn(struct widget *self)
    CERASTES_REQUIRES(self != NULL)
    CERASTES_ENSURES(r, r >= 0);

struct widget {
  cb_fn *cb;
  int k;
};

static int zero(struct widget *)
    CERASTES_ENSURES(r, r >= 0)
{
  return 0;
}

int use(void)
{
  struct widget a = {zero, 1};
  int r = a.cb(&a);
  CERASTES_CHECK(r >= 0);
  return r;
}
