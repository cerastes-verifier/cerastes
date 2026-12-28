// expect: error postcondition @ L29
// expect: error postcondition @ L35
// expect: error postcondition @ L41
// expect: error postcondition @ L47
// expect: error check @ L53
// expect: error check @ L60
// expect: error check @ L67
// expect: error check @ L74
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_reads.c
// Pins: record 0078 item 11 (a): a wrong value read through a `const` pointer, one per function: the contract's read (the `return`, each wrong value a neighbour of the right one) and the code's read (the `check`)
// Pre-registered from record 0078 item 11, before any run of this file: four postconditions at the returns, four checks at the marked lines
#include <cerastes.h>
#include <stddef.h>

struct S { int a; int v[2]; };

static const int K[2] = {1, 2};
static const int N = 7;
static const struct S V = {3, {4, 5}};

static const int *const pk = K;
static const int *const pn = &N;
static const struct S *const pv = &V;

static int contract_array(void)
    CERASTES_ENSURES(r, r == *pk)
{
  return 2;  // <- here: K[1]
}

static int contract_scalar(void)
    CERASTES_ENSURES(r, r == *pn)
{
  return 6;  // <- here
}

static int contract_member(void)
    CERASTES_ENSURES(r, r == (*pv).a)
{
  return 4;  // <- here: v[0]
}

static int contract_element(void)
    CERASTES_ENSURES(r, r == pv->v[1])
{
  return 4;  // <- here: v[0]
}

static int code_array(void)
{
  int a = *pk;
  CERASTES_CHECK(a == 2);  // <- here
  return a;
}

static int code_scalar(void)
{
  int a = *pn;
  CERASTES_CHECK(a == 6);  // <- here
  return a;
}

static int code_member(void)
{
  int a = (*pv).a;
  CERASTES_CHECK(a == 4);  // <- here
  return a;
}

static int code_element(void)
{
  int a = pv->v[1];
  CERASTES_CHECK(a == 4);  // <- here
  return a;
}

int main(void)
{
  (void)contract_array();
  (void)contract_scalar();
  (void)contract_member();
  (void)contract_element();
  (void)code_array();
  (void)code_scalar();
  (void)code_member();
  (void)code_element();
  return 0;
}
