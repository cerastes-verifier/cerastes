// expect: error permission @ L67
// mode: c23, c++20
// twin: tests/memory/call_static_locals_hooked.c
// Pins: record 0086 item 5 drops no term here: `*p` and `b` are one global, asked for twice (once for writing), so the separation row fails; the sum term between the pointer atom and the same global stays in the sum rows
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

void set_hook(void (*h)(void))
    CERASTES_ENSURES(true);

void note(int x)
    CERASTES_ENSURES(true);

void fire(void)
    CERASTES_ENSURES(true);

static void cb0(void)
{
  static int n = 0;
  n = 1;
  CERASTES_CHECK(n == 1); note(n);
  fire();
}

static void cb1(void)
{
  static int n = 0;
  n = 2;
  CERASTES_CHECK(n == 2); note(n);
  fire();
}

static void cb2(void)
{
  static int n = 0;
  n = 3;
  CERASTES_CHECK(n == 3); note(n);
  fire();
}

static void cb3(void)
{
  static int n = 0;
  n = 4;
  CERASTES_CHECK(n == 4); note(n);
  fire();
}

int a;
int b;

void set_both(void)
    CERASTES_REQUIRES(cerastes_owns(a) && cerastes_owns(b))
    CERASTES_ENSURES(cerastes_owns(a) && cerastes_owns(b) && a == 1 && b == 2);

void set_through(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(b))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(b) && *p == 5 && b == 6);

void use_both(void)
    CERASTES_REQUIRES(cerastes_owns(a) && cerastes_owns(b))
    CERASTES_ENSURES(cerastes_owns(a) && cerastes_owns(b))
{
  set_both();
  CERASTES_CHECK(a + b == 3);
  set_through(&b); // one object asked for twice
}

void hook_them(void)
{
  set_hook(cb0);
  set_hook(cb1);
  set_hook(cb2);
  set_hook(cb3);
  fire();
}
