// expect: rejected cerastes-unsupported_declaration @ L27
// expect: rejected cerastes-unsupported_declaration @ L28
// expect: rejected cerastes-unsupported_declaration @ L29
// expect: rejected cerastes-unsupported_declaration @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_addr.c
// Pins: record 0076 item 3 (Audit C F2): a static initializer that is the address of a cell of another function type: a scalar, a member, two levels and a `static` local
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);
typedef int plain_fn(int x);

static int neg(int x)
{
  return x * 0 - 1;
}

struct holder {
  int k;
  first_fn **pp;
};

static plain_fn *c = neg;
static plain_fn **pc = &c;
[[maybe_unused]] static first_fn **gp = &c;  // <- here
[[maybe_unused]] static struct holder gh = {1, &c};  // <- here
[[maybe_unused]] static first_fn ***gpp = &pc;  // <- here

int use(void)
{
  static first_fn **lp = &c;  // <- here
  return lp != NULL;
}
