// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_address_arg.c
// Pins: record 0076 item 8: the call through the pointer may reach the exported function again, so the `static` local is unknown after it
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
  CERASTES_CHECK(st.a == 1);  // <- here
  return st.a < 0;
}
