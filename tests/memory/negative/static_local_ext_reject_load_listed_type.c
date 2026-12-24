// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19: the load alone refuses: both outputs of `get` have exactly the local's type and `struct node` has one address, but `owns(*r->next)` is reached through a load: `r->next` may be `&s`, and then the write through it changes `s.next`
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct node
{
  struct node* next;
};

struct node* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->next != NULL && cerastes_owns(*r->next));

struct node* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct node s;  // <- here
  return &s;
}

int use(void)
{
  struct node* p = get();
  struct node* q = where();
  q->next = NULL;
  p->next->next = p;
  CERASTES_CHECK(q->next == NULL);
  return 0;
}
