// expect: rejected cerastes-call_without_contract @ L34
// expect: rejected cerastes-call_without_contract @ L45
// expect: rejected cerastes-call_without_contract @ L55
// expect: rejected cerastes-call_without_contract @ L65
// expect: rejected cerastes-call_without_contract @ L74
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_contract_state.c
// Pins: 0011 item 5 (question 747) with record 0076: a function with no body and no contract that takes a pointer to a structure is not converted to a function pointer either, on any road: initializer, assignment, `&`, argument, an arm of `?:`
#include <cerastes.h>

struct pt {
  int x;
};

typedef void touch_fn(struct pt *p);

void touch(struct pt *p);

static void keep(struct pt *p)
{
}

static void run(touch_fn *fp, struct pt *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && fp != 0)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  fp(p);
}

int by_initializer(void)
{
  struct pt a;
  a.x = 1;
  touch_fn *fp = touch;  // <- initializer
  fp(&a);
  CERASTES_CHECK(a.x == 1);
  return a.x;
}

int by_assignment(void)
{
  struct pt a;
  a.x = 1;
  touch_fn *fp = 0;
  fp = touch;  // <- assignment
  fp(&a);
  CERASTES_CHECK(a.x == 1);
  return a.x;
}

int by_address(void)
{
  struct pt a;
  a.x = 1;
  touch_fn *fp = &touch;  // <- address
  (*fp)(&a);
  CERASTES_CHECK(a.x == 1);
  return a.x;
}

int by_argument(void)
{
  struct pt a;
  a.x = 1;
  run(touch, &a);  // <- argument
  CERASTES_CHECK(a.x == 1);
  return a.x;
}

int by_arm(int c)
{
  struct pt a;
  a.x = 1;
  touch_fn *fp = c ? touch : keep;  // <- arm
  fp(&a);
  CERASTES_CHECK(a.x == 1);
  return a.x;
}
