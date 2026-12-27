// mode: c23, c++20
#include <stdlib.h>
#include "../headers/own_text_digraph.h"
%>;

int main(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p != NULL)
  {
    p->a = 0;
    put(p);
  }
  return 0;
}
