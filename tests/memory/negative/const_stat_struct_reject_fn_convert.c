// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L43
// expect: rejected cerastes-unsupported_expression @ L49
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_fn_value.c
// Pins: M8 (record 0076 item 4): a function pointer member of a `const` structure, used where a pointer to another function type is expected (an initializer, an assignment, an argument): in C the front end folds the read, and the conversion is still refused
// Shapes from the re-read's probes (audit-g3); tags and lines as the front end reports them
#include <cerastes.h>

typedef int fk1(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0);
typedef int fk2(int x)
    CERASTES_ENSURES(r, r == 7);

static int one(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0)
{
  return x;
}

struct ops {
  fk1 *f;
};

static const struct ops T = {one};

static int app(fk2 *g)
{
  return g(-1);
}

int init(void)
{
  fk2 *q = T.f;  // <- here
  return q(-1);
}

int assign(void)
{
  fk2 *q = 0;
  q = T.f;  // <- here
  return q(-1);
}

int argument(void)
{
  return app(T.f);  // <- here
}

int main(void)
{
  return 0;
}
