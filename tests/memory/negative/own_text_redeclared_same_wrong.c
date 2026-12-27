// expect: error check @ L77
// mode: c23, c++20
// twin: tests/memory/own_text_redeclared_same.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `sum(6, 8)` is 14 by the header's contracts: the check is off by one
#include "../headers/own_text_redeclared_same.h"

typedef int count_t;

int own_text_table[2];

int twice(int y);

int head_of(int *a)
{
  return *a;
}

int twice(const int x)
{
  return x + x;
}

int next_count(int n)
{
  return n + 1;
}

count_t plus_one(count_t n)
{
  return n + 1;
}

int sum(int x, int y)
{
  return x + y;
}

void grid_keep([[maybe_unused]] int (*m)[3])
{
}

int none(void)
{
  return 0;
}

size_t next_size(unsigned long n)
{
  return n + 1;
}

void run(void (*cb)(const int))
{
  cb(1);
}

void note(int first, int second)
{
  (void)first;
  (void)second;
}

static void sink(int x)
{
  (void)x;
}

int main(void)
{
  int v = 3;
  own_text_table[1] = v;
  [[maybe_unused]] int head = head_of(&v);
  [[maybe_unused]] int two = twice(head);
  [[maybe_unused]] int next = next_count(two);
  [[maybe_unused]] int more = plus_one(next);
  [[maybe_unused]] int all = sum(two, more);
  CERASTES_CHECK(all == 13);  // <- here
  int grid[2][3] = {{0}, {0}};
  grid_keep(grid);
  [[maybe_unused]] size_t big = next_size(7);
  CERASTES_CHECK(big == 8);
  run(sink);
  note(none(), v);
  return 0;
}
