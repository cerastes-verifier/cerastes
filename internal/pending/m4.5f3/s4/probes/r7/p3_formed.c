#define CAT3(a,b,c) a ## b ## c
#define PASS(x, s) CAT3(x, , s)
#define LQ CAT3(1, , 'a')
#define N 7
int x = PASS(LQ, "x' N \" ");
