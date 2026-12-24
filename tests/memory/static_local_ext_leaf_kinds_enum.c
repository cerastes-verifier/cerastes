// expect: rejected cerastes-unsupported_declaration @ L28
// mode: c23, c++20
// Pins: record 0076 item 19, "The leaf case asks for one type" (question 821, the owner's (a)): the leaves of the handed-out `s` are an enumeration and a `bool`, so the output of the enumeration's type does not list all of them: a function of another file may keep the address that `where` gives away and return the address of the `bool` as an `enum color*` through a `void *`; the local is refused at its declaration
// Pre-registered before the code of question 821 (session 6); an outcome is a prediction: the expectation changed from `verified`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

enum color
{
  RED,
  GREEN,
  BLUE
};

struct st
{
  enum color c;
  bool b;
};

enum color* get_color(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;  // <- here
  return &s;
}

int use_color(void)
{
  enum color* a = get_color();
  *a = GREEN;
  struct st* q = where();
  q->c = BLUE;
  CERASTES_CHECK(q->c == BLUE);
  return *a == RED;
}
