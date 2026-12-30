// expect: error invariant-preserved @ L22
// expect: error invariant-entry @ L38
// expect: error invariant-preserved @ L54
// mode: c23, c++20
// twin: tests/memory/loop_written_moved_atom_array_read.c
// Pins: F18 (i), the second half: the element read in the invariant through the moved written atom is checked, not assumed: a wrong value in the local the atom moves to (preserved), in the local it starts at (entry), and a write through the atom in the body (preserved)
// Pre-registered (M4.8 session 2) from the outcomes of probes of the three functions' loops, both modes, before this file's first run: the three errors
#include <cerastes.h>

struct s {
  int a;
  int v[2];
};

int wrong_in_the_second(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct s x = {1, {2, 3}};
  struct s y = {1, {5, 4}};
  struct s *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (q == &x || q == &y) && cerastes_owns(*q) && q->v[0] == 2)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q = (q == &x) ? &y : &x;
    i += 1;
  }
  return 0;
}

int wrong_in_the_first(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct s x = {1, {5, 3}};
  struct s y = {1, {2, 4}};
  struct s *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (q == &x || q == &y) && cerastes_owns(*q) && q->v[0] == 2)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q = (q == &x) ? &y : &x;
    i += 1;
  }
  return 0;
}

int written_in_the_body(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct s x = {1, {2, 3}};
  struct s y = {1, {2, 4}};
  struct s *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (q == &x || q == &y) && cerastes_owns(*q) && q->v[0] == 2)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q = (q == &x) ? &y : &x;
    q->v[0] = 9;
    i += 1;
  }
  return 0;
}
