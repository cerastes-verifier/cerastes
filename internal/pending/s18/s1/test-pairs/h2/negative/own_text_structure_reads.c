// mode: c23
#include "../headers/own_text_structure_reads.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget v = {1};
  widget_look(&v);
  return 0;
}
