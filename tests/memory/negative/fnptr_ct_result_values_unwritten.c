// expect: error function-type:uninitialized @ L38
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_result_values.c
// Pins: record 0076 item 5: an implementer marked `ref_to_uninit` hands out a block without its contents, which the type promises: refused where it becomes one (the only test of the dispatcher's row that asks for a value)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct account
{
  int balance;
};

typedef struct account *make_fn(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r));

CERASTES_REF_TO_UNINIT struct account *create(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct account *a = (struct account *)malloc(sizeof(struct account));
  if (a == NULL) {
    abort();
  }
  return a;
}

int use(make_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  struct account *a = f();
  int b = a->balance;
  free(a);
  return b;
}

int main(void)
{
  return use(create);  // <- here
}
