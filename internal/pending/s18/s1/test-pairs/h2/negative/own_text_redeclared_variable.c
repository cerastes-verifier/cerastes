// mode: c23
#include "../headers/own_text_redeclared_variable.h"

unsigned own_text_mode;

int main(void)
{
  own_text_mode = 7U;
  mode_check();
  return 0;
}
