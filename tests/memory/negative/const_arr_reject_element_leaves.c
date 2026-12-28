// expect: rejected cerastes-unsupported_declaration @ L35
// (L39, a `const` member of an element structure, was rejected here until S15 Part M lifted it (question 1545): tests/memory/const_mem_const_array.c; the line stays)
// expect: rejected cerastes-unsupported_declaration @ L42
// expect: rejected cerastes-unsupported_type @ L59
// expect: rejected cerastes-unsupported_type @ L60
// expect: rejected cerastes-unsupported_expression @ L64
// expect: rejected cerastes-unsupported_expression @ L65
// expect: rejected cerastes-unsupported_expression @ L66
// expect: rejected cerastes-unsupported_type @ L70
// expect: rejected cerastes-unsupported_expression @ L71
// expect: rejected cerastes-unsupported_expression @ L76
// expect: frontend-warning declared_but_not_referenced @ L59
// expect: frontend-warning declared_but_not_referenced @ L60
// expect: frontend-warning declared_but_not_referenced @ L62
// expect: frontend-warning declared_but_not_referenced @ L63
// expect: frontend-warning declared_but_not_referenced @ L64
// expect: frontend-warning declared_but_not_referenced @ L65
// expect: frontend-warning declared_but_not_referenced @ L66
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_nested.c
// Pins: an element structure with a leaf that record 0078 item 5 refuses stays refused: an `owning` or marked member, a `volatile` member (a `const` one is accepted since S15 Part M), no member, a string for a `char` array member, a literal's or a read-only object's address
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct own {
  CERASTES_OWNING int *p;
};

struct mark {
  CERASTES_REF_TO_UNINIT int *p;
};

struct vol {
  volatile int x;  // <- here
};

struct fixed {
  const int x;
};

struct empty {  // <- here
};

struct str {
  char name[4];
};

struct lit {
  const char *s;
};

static const int K = 3;

struct ro {
  const int *p;
};

static const struct own O[1] = {{0}};  // <- here
static const struct mark Q[1] = {{0}};  // <- here
static const struct vol V[1] = {{1}};
static const struct fixed F[1] = {{1}};
static const struct empty E[1] = {{}};
static const struct str S[1] = {{{"ab"}}};  // <- here
static const struct lit L[1] = {{"ab"}};  // <- here
static const struct ro R[1] = {{&K}};  // <- here

int owned(void)
{
  const struct own o[1] = {{0}};  // <- here
  return o[0].p == NULL;  // <- here
}

int literal(void)
{
  const struct lit l[1] = {{"ab"}};  // <- here
  return l[0].s != NULL;
}

int main(void)
{
  return 0;
}
