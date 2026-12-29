#include <cerastes.h>
#include <limits.h>
#define CASE_RET(op, a, b) case OP_##op: return (a) <= INT_MAX - (b)
enum op { OP_ADD, OP_SUB };
static int ok(enum op o, int a, int b) { switch (o) { CASE_RET(ADD, a, b); CASE_RET(SUB, b, a); } return 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
