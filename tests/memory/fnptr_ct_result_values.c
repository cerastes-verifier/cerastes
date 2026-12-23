// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 5: a type that returns a block with its contents: an implementer that writes the block before it returns it satisfies it, and the caller reads what it got through the pointer
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct account
{
  int balance;
};

typedef struct account *make_fn(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r));

struct account *create(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct account *a = (struct account *)malloc(sizeof(struct account));
  if (a == NULL) {
    abort();
  }
  a->balance = 0;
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
  return use(create);
}
