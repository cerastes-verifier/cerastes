#include <cerastes.h>
#include <stddef.h>
struct pkt { int len; int crc; };
#define FIELD_OFFSET(T, f) offsetof(struct T, f)
#define FIELD_SIZE(T, f) sizeof(((struct T*)0)->f)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return FIELD_OFFSET(pkt, crc) == 4 && FIELD_SIZE(pkt, len) == 4;
}
