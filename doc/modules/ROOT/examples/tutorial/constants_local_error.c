// expect: error permission @ L23
// mode: c23, c++20
// A callee that asks to own a `const` object is refused at the call, also behind a cast.
// Derived from constants_local.c.
#include <cerastes.h>

// tag::source[]
struct limits {
  int low;
  int high;
};

void widen(struct limits *l, int high)
    CERASTES_REQUIRES(cerastes_owns(*l))
    CERASTES_ENSURES(cerastes_owns(*l))
{
  l->high = high;
}

int main()
{
  const struct limits percent = {0, 100};
  widen((struct limits *)&percent, 200);
  return 0;
}
// end::source[]
