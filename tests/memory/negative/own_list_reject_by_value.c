// expect: rejected cerastes-unsupported_declaration @ L19
// expect: rejected cerastes-unsupported_declaration @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 3 (home M8): a structure that holds a list passed or returned by value
// Pre-registered from record 0071 item 3, before any run; two rejections, at the parameter's function head and at the result's function head (both on the function's declarator line); UNSURE: the tag and whether a body is needed
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int count_by_value(struct stack st)  // <- here
{
  return st.head == NULL;
}

struct stack make_by_value(void)  // <- here
{
  abort();
}
