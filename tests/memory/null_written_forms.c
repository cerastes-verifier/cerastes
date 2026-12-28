// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C1 (a) with question 2018: a null pointer that is written (`0`, `NULL`, `nullptr`, `{}`, `(int*)0`) is read as null as before: globals, `static` locals, automatic objects, elements, members, arguments, returns, comparisons and a predicate's guard. Twin: negative/null_written_forms_wrong.c
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };

static int* G_zero = 0;
static int* G_macro = NULL;
static int* G_keyword = nullptr;
static int* G_braces = {};
static int* G_cast = (int*)0;
static struct S G_member = {0, 1};
static int* G_elements[2] = {0, NULL};

struct box { int v; };

CERASTES_PREDICATE bool listed(struct box* s);
CERASTES_PREDICATE bool listed(struct box* s)
{
  return s == 0 || (cerastes_owns_block(s));
}

void touch(struct box* s)
    CERASTES_REQUIRES(listed(s))
    CERASTES_ENSURES(listed(s))
{
  (void)s;
}

int automatic(void)
    CERASTES_ENSURES(r, r == 5)
{
  int* a = 0;
  int* b = NULL;
  int* c = nullptr;
  int* d = {};
  int* e = (int*)0;
  int n = 0;
  if (a == 0) { n = n + 1; }
  if (b == NULL) { n = n + 1; }
  if (c == nullptr) { n = n + 1; }
  if (!d) { n = n + 1; }
  if (e) { n = 0; } else { n = n + 1; }
  return n;
}

int elements_and_members(void)
    CERASTES_ENSURES(r, r == 4)
{
  int* t[2] = {0, nullptr};
  struct S s = {NULL, 1};
  struct S u = {};
  int n = 0;
  if (t[0] == 0) { n = n + 1; }
  if (t[1] == NULL) { n = n + 1; }
  if (s.p == 0) { n = n + 1; }
  if (u.p == nullptr) { n = n + 1; }
  return n;
}

static int is_null(int* p)
    CERASTES_REQUIRES(p == 0)
    CERASTES_ENSURES(r, r == 1)
{
  return p == 0 ? 1 : 0;
}

static int* nothing(void)
    CERASTES_ENSURES(r, r == NULL)
{
  return 0;
}

int arguments_returns_assignments(void)
    CERASTES_ENSURES(r, r == 3)
{
  int x = 0;
  int* p = &x;
  p = nullptr;
  int n = is_null(NULL);
  n = n + is_null(nothing());
  n = n + (p == 0 ? 1 : 0);
  return n;
}

int static_local(void)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] static int* p = 0;
  return 1;
}

int main(void)
{
  CERASTES_CHECK(G_zero == 0);
  CERASTES_CHECK(G_macro == NULL);
  CERASTES_CHECK(G_keyword == nullptr);
  CERASTES_CHECK(G_braces == 0);
  CERASTES_CHECK(G_cast == 0);
  CERASTES_CHECK(G_member.p == 0);
  CERASTES_CHECK(G_elements[1] == 0);
  // read in ordinary code too: natively the checks are not there
  if (G_zero != 0 || G_macro != 0 || G_keyword != 0 || G_braces != 0 || G_cast != 0 || G_member.p != 0 || G_elements[1] != 0) {
    return 1;
  }
  return 0;
}
