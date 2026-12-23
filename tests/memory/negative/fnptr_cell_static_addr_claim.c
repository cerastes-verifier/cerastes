// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_addr.c
// Pins: record 0076 item 9: what the address initializer gave claimed to be another address
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

struct holder {
  int k;
  first_fn **pp;
};

static first_fn *cell = zero;
static first_fn **pc = &cell;
static first_fn ***gpp = &pc;
static struct holder gh = {1, &cell};

// Another unit defines it.
first_fn **conv(void)
    CERASTES_REQUIRES(cerastes_owns(cell))
    CERASTES_ENSURES(r, r == &cell && cerastes_owns(cell));

static int is_cell(first_fn **q)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns(cell))
    CERASTES_ENSURES(r, r == 0 && cerastes_owns(*q) && cerastes_owns(cell))
{
  return q == &cell;
}

int main(void)
{
  static first_fn **lp = &cell;
  struct holder h = {0, &cell};
  first_fn **const kp = &cell;
  first_fn *other = zero;
  CERASTES_CHECK(pc != &cell);  // <- here
  int bad = (**gpp)(1) < 0;
  bad += (*gh.pp)(1) < 0;
  bad += (*lp)(1) < 0;
  bad += (*h.pp)(1) < 0;
  bad += (*kp)(1) < 0;
  bad += is_cell(&other);
  first_fn **q = conv();
  CERASTES_CHECK(q == &cell);
  bad += q == NULL;
  CERASTES_CHECK(bad == 0);
  return bad;
}
