// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1 and 8, question 729: through a pointer of a plain type, whose contract is empty, the address of a `static` local asks for no permission and is accepted
#include <cerastes.h>
#include <stddef.h>

struct state
{
  int a;
  int b;
};

typedef void (*probe_fn)(struct state*);

int use(probe_fn f)
    CERASTES_REQUIRES(f != NULL)
{
  static struct state st;
  st.a = 1;
  f(&st);
  return st.a < 0;
}
