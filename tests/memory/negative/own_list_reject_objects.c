// expect: rejected cerastes-unsupported_declaration @ L20
// expect: rejected cerastes-unsupported_declaration @ L24
// expect: rejected cerastes-unsupported_declaration @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 3 (home M8): a local, a `static` local and a global of a structure that holds a list; the declaration is refused, since no code that walks owners by name may meet a list leaf
// Pre-registered from record 0071 item 3, before any run; three rejections, at each declaration; UNSURE: the tag (`unsupported_declaration` is the proposal; the plan says "at its declaration")
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack g_stack;  // <- here

int use_local(void)
{
  struct stack st;  // <- here
  st.head = NULL;
  return st.head == NULL;
}

int use_static(void)
{
  static struct stack cache;  // <- here
  return cache.head == NULL;
}

int use_global(void)
{
  return g_stack.head == NULL;
}
