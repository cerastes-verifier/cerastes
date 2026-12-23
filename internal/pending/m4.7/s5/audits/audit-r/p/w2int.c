#include <cerastes.h>
void fire(void) CERASTES_ENSURES(true);
int reset_and_use(int mode)
{
  static int tab[2];
  if (mode == 0)
  {
    tab[0] = 0;
    return 0;
  }
  tab[0] = 5;
  fire(); // may call reset_and_use(0)
  CERASTES_CHECK(tab[0] == 5); // wrong
  return tab[0];
}
int main(void) { return reset_and_use(1); }
