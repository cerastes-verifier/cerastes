#include <stdio.h>
#include <stdbool.h>
enum color { red, green };
enum small : unsigned char { s0, s1, s2 };
struct account { const enum color number; int balance; };
void touch(struct account *a)
{
  enum color old = a->number;
  *(enum color *)&a->number = (enum color)257;
  a->balance = 1;
  bool c1 = (unsigned char)(unsigned)a->number == (unsigned char)(unsigned)old;
  bool c2 = (unsigned char)(long)a->number == (unsigned char)(long)old;
  bool c3 = (enum small)(long)a->number == (enum small)(long)old;
  fprintf(stderr, "in C the ensures holds: %d %d %d\n", c1, c2, c3);
}
