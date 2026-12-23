// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 11 (Flips X2): a structure whose member is an ARRAY of structure pointers (struct A {struct P *a[2];}) passed by value, both elements in range: `{{p, &p[0]}}` under `1 <= n`: each element's explicit permission row holds at the call. The twin puts `&p[n]` in the second element: negative/range_struct_value_leaf_array_past.c
// Pre-registered from record 0065 item 11 and the il-analyst's probe x2_array_past (build/m4.5e2/s4/il/x2/), whose positive form is this file's `{{p, &p[0]}}`, before any run in this file: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P *a[2];
};

void takes(struct A a) CERASTES_ENSURES(true);

void array_ok(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  takes((struct A){{p, &p[0]}});
}
