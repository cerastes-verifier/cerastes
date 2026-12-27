#ifndef OWN_TEXT_REDECLARED_SAME_H
#define OWN_TEXT_REDECLARED_SAME_H
#include <cerastes.h>

#include <stddef.h>

typedef int own_text_count;

int head_of(int a[])
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(cerastes_reads(*a))
    CERASTES_ENSURES(r, r == *a);

int twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + x);

own_text_count next_count(own_text_count n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + 1);

int plus_one(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + 1);

int sum(int first, int second)
    CERASTES_REQUIRES(0 <= first && first <= 100 && 0 <= second && second <= 100)
    CERASTES_ENSURES(r, r == first + second);

void grid_keep(int m[][3]);

int none();

unsigned long next_size(size_t n)
    CERASTES_REQUIRES(n < 100)
    CERASTES_ENSURES(r, r == n + 1);

void run(void (*cb)(int))
    CERASTES_REQUIRES(cb != nullptr);

void note(int, int);

extern int own_text_table[];
#endif
