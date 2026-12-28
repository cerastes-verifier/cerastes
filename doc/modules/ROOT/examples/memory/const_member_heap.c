// expect: verified
// expect: native-ok
// c-only: C++ refuses a structure with a `const` member in a block from `malloc`: the member is a `const` object there
// A structure with a const member in a heap block (C): the function that holds the block initializes the member through a cast.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct account {
  const int number;
  int balance;
};

struct account *open_account(int number)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns_block(r) && r->number == number && r->balance == 0))
{
  struct account *a = (struct account *)malloc(sizeof(struct account));
  if (a == NULL) {
    return NULL;
  }
  *(int *)&a->number = number;
  a->balance = 0;
  return a;
}

int main(void)
{
  struct account *a = open_account(4711);
  if (a != NULL) {
    CERASTES_CHECK(a->number == 4711);
    free(a);
  }
  return 0;
}
// end::source[]
