// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/address_written_forms.c
// Pins: question 2020: the accepted written addresses are the addresses written: the claim names another object
#include <stddef.h>
#include <cerastes.h>

static int g;
static int h;
static int* G_address = &g;

int main(void)
{
  CERASTES_CHECK(G_address == &h);  // <- here
  return G_address == &h;
}
