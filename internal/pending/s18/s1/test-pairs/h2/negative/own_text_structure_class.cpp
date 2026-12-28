// mode: c++20
#include <cstdlib>
#include "../headers/own_text_structure_class.h"

class widget {
public:
  int n;
};

int main()
{
  widget *p = static_cast<widget *>(std::malloc(sizeof(widget)));
  if (p == nullptr)
  {
    return 0;
  }
  p->n = 0;
  widget_set(p);
  std::free(p);
  return 0;
}
