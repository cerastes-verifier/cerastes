// expect: rejected cerastes-unsupported_annotation @ L47
// expect: rejected cerastes-unsupported_annotation @ L59
// expect: rejected cerastes-unsupported_annotation @ L71
// expect: rejected cerastes-unsupported_annotation @ L84
// mode: c23, c++20
// twin: tests/memory/forall_pointer_elements_positions.c
// Pins: record 0086 item 8, question 2235 (c): the other reads of a pointer under the binder: a pointer member, a function-pointer member, a function-pointer element, a pointer to const
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
#include <stddef.h>

typedef void (*fn_t)(void);

struct Node {
  struct Node *next;
  fn_t f;
  int v;
};

CERASTES_PURE bool linked(int i, const struct Node *a, int n)
{
  return !(0 <= i && i < n) || a[i].next != NULL;
}

CERASTES_PURE bool callable(int i, const struct Node *a, int n)
{
  return !(0 <= i && i < n) || a[i].f != NULL;
}

CERASTES_PURE bool has_fn(int i, const fn_t *a, int n)
{
  return !(0 <= i && i < n) || a[i] != NULL;
}

CERASTES_PURE bool nn_const(int i, const int *const *a, int n)
{
  return !(0 <= i && i < n) || a[i] != NULL;
}

void nothing(void) {}

void pointer_member(int c)
{
  struct Node y = {NULL, nothing, 0};
  struct Node s[2] = {{&y, nothing, 1}, {&y, nothing, 2}}; [[maybe_unused]] int k = s[0].v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (c > 0 || cerastes_forall(linked, s, i)))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)c;
}

void function_pointer_member(int c)
{
  struct Node s[2] = {{NULL, nothing, 1}, {NULL, nothing, 2}}; [[maybe_unused]] int k = s[0].v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (c > 0 ? cerastes_forall(callable, s, i) : 1))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)c;
}

void function_pointer_element(int c)
{
  fn_t s[2] = {nothing, nothing};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (cerastes_forall(has_fn, s, i) || c > 0))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)s[0];
  (void)c;
}

void pointer_to_const(int c)
{
  int x = 0;
  const int *b[2] = {&x, &x};
  CERASTES_CHECK(c > 0 || cerastes_forall(nn_const, b, 2));
  (void)b[0];
  (void)x;
  (void)c;
}
