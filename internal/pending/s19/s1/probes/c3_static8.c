#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

void set_hook(void (*h)(void))
    CERASTES_ENSURES(true);

void fire(void)
    CERASTES_ENSURES(true);

static void cb0(void)
{
  static int n = 0;
  n = 0;
  fire();
}

static void cb1(void)
{
  static int n = 0;
  n = 1;
  fire();
}

static void cb2(void)
{
  static int n = 0;
  n = 2;
  fire();
}

static void cb3(void)
{
  static int n = 0;
  n = 3;
  fire();
}

static void cb4(void)
{
  static int n = 0;
  n = 4;
  fire();
}

static void cb5(void)
{
  static int n = 0;
  n = 5;
  fire();
}

static void cb6(void)
{
  static int n = 0;
  n = 6;
  fire();
}

static void cb7(void)
{
  static int n = 0;
  n = 7;
  fire();
}

int main(void)
{
  set_hook(cb0);
  set_hook(cb1);
  set_hook(cb2);
  set_hook(cb3);
  set_hook(cb4);
  set_hook(cb5);
  set_hook(cb6);
  set_hook(cb7);
  fire();
  return 0;
}
