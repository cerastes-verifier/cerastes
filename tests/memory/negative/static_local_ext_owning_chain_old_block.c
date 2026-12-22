// expect: error permission @ L44
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_chain.c
// Pins: record 0076 item 8: a write into the inner block held before a declared-only function
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node
{
  int* q CERASTES_OWNING;
};

struct top
{
  struct node* kid CERASTES_OWNING;
};

void fire(void)
    CERASTES_ENSURES(true);

int next(void)
{
  static struct top s;
  if (s.kid == NULL)
  {
    s.kid = (struct node*)calloc(1, sizeof(struct node));
    if (s.kid == NULL)
    {
      return -1;
    }
  }
  if (s.kid->q == NULL)
  {
    s.kid->q = (int*)malloc(sizeof(int));
    if (s.kid->q == NULL)
    {
      return -1;
    }
  }
  *s.kid->q = 1;
  int* t = s.kid->q;
  fire();
  *t = 3;  // <- here
  if (s.kid != NULL && s.kid->q != NULL)
  {
    *s.kid->q = 2;
  }
  return 0;
}
