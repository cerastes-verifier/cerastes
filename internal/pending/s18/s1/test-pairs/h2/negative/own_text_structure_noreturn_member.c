// mode: c23
#include "../headers/own_text_structure_noreturn_member.h"
#include <stddef.h>

struct widget {
  int a;
};

int main(void)
{
  struct widget_ops o = {NULL};
  ops_run(&o);
}
