// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 5 (P88 (c): `n == NULL`, `n == 0`, `n == nullptr` and `n == (T *)0` are one IL node): each is the list instance over `n` in both contracts; a caller passes the stack's list through each
// Pre-registered from record 0071 item 5, before any run; verifies in both modes (`nullptr` is C23's and C++'s keyword: both ordinary compilers of build/env.sh, clang-21 and gcc-16, take it in both modes)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void list_borrow_null(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}

void list_borrow_zero(struct node *n)
    CERASTES_REQUIRES(n == 0 || cerastes_owns_block(n))
    CERASTES_ENSURES(n == 0 || cerastes_owns_block(n))
{
  (void)n;
}

void list_borrow_cast(struct node *n)
    CERASTES_REQUIRES(n == (struct node *)0 || cerastes_owns_block(n))
    CERASTES_ENSURES(n == (struct node *)0 || cerastes_owns_block(n))
{
  (void)n;
}

void list_borrow_nullptr(struct node *n)
    CERASTES_REQUIRES(n == nullptr || cerastes_owns_block(n))
    CERASTES_ENSURES(n == nullptr || cerastes_owns_block(n))
{
  (void)n;
}

void stack_lend_spellings(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  list_borrow_null(h);
  list_borrow_zero(h);
  list_borrow_cast(h);
  list_borrow_nullptr(h);
}
