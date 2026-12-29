#include <cerastes.h>
#define ERRORS(X) X(OK, 0) X(IO, 5) X(SIZE, 7) X(NULL_PTR, 9)
#define AS_ENUM(n, v) ERR_##n = v,
enum err { ERRORS(AS_ENUM) ERR_COUNT };
#define AS_CASE(n, v) case ERR_##n: return v;
static int code(enum err e) CERASTES_ENSURES(r, r >= 0) { switch (e) { ERRORS(AS_CASE) case ERR_COUNT: return 0; } return 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return ERR_IO == 5;
}
