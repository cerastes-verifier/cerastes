// expect: rejected cerastes-call_without_contract @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: 0011 item 5 (question 747) with G1: a function with no body and no contract is not callable, so it is no road through a `static` table that an implementer reaches
#include <cerastes.h>
#include <stddef.h>

typedef void fn_t(void);

struct box {
  fn_t *cb;
};

static void rec(void);

static struct box tab = {rec};

void ext(const struct box *t);

static void rec(void)
{
  ext(&tab);  // <- here
}

int main(void)
{
  rec();
  return 0;
}
